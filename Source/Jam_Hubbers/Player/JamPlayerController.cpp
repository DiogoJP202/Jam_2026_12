#include "Player/JamPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "Camera/CameraComponent.h"
#include "Data/DocumentDefinition.h"
#include "Engine/GameInstance.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "Interaction/InteractionComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Systems/InventorySubsystem.h"
#include "Systems/JournalSubsystem.h"
#include "Systems/ProgressSubsystem.h"
#include "Systems/TimelineSubsystem.h"
#include "Testing/JamSmokeTest.h"
#include "TimerManager.h"
#include "UI/JamHUDWidget.h"
#include "UI/JamMenuWidget.h"

namespace
{
	/** Opcao de URL: pula o menu inicial ao recarregar o mapa. */
	const TCHAR* SkipMenuOption = TEXT("SkipMenu");
}

AJamPlayerController::AJamPlayerController()
{
	Interaction = CreateDefaultSubobject<UInteractionComponent>(TEXT("Interaction"));
	HUDClass = UJamHUDWidget::StaticClass();
	MenuClass = UJamMenuWidget::StaticClass();
}

void AJamPlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (!IsLocalController())
	{
		return;
	}

	if (UEnhancedInputLocalPlayerSubsystem* Input = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		for (const UInputMappingContext* Context : MappingContexts)
		{
			Input->AddMappingContext(Context, 0);
		}
	}

	const UGameInstance* Game = GetGameInstance();
	UTimelineSubsystem* Timeline = Game->GetSubsystem<UTimelineSubsystem>();
	Game->GetSubsystem<UJournalSubsystem>()->OnDocumentOpened.AddDynamic(this, &AJamPlayerController::HandleDocumentOpened);
	Game->GetSubsystem<UProgressSubsystem>()->OnFactAdded.AddDynamic(this, &AJamPlayerController::HandleFactAdded);
	Timeline->OnTransitionStarted.AddDynamic(this, &AJamPlayerController::HandlePeriodEvent);
	Timeline->OnTransitionFinished.AddDynamic(this, &AJamPlayerController::HandlePeriodEvent);

	if (HUDClass)
	{
		CreateWidget<UUserWidget>(this, HUDClass)->AddToViewport();
	}
	if (MenuClass)
	{
		Menu = CreateWidget<UJamMenuWidget>(this, MenuClass);
		Menu->AddToViewport(10);
	}
	Timeline->StartInWorld();
	ShowScreen(Menu && !GetWorld()->URL.HasOption(SkipMenuOption) ? EJamScreen::MainMenu : EJamScreen::Gameplay);

#if !UE_BUILD_SHIPPING
	if (FParse::Param(FCommandLine::Get(), TEXT("JamSmoke")))
	{
		NewObject<UJamSmokeTest>(this)->RegisterComponent();
	}
#endif
}

void AJamPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	if (const ACharacter* MyCharacter = Cast<ACharacter>(InPawn))
	{
		MyCharacter->GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;
	}

	CameraMount = InPawn->FindComponentByClass<UCameraComponent>();
	if (CameraMount)
	{
		USceneComponent* Parent = CameraMount->GetAttachParent();
		if (Parent && Parent != InPawn->GetRootComponent())
		{
			CameraMount = Parent;
		}
		CameraMountHeight = CameraMount->GetRelativeLocation().Z;
		CameraMount->AddWorldOffset(InPawn->GetActorForwardVector() * CameraForwardOffset);
	}
}

void AJamPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	// A camera segue a cabeca da animacao, e o template nao tem animacao de agachar: desce aqui.
	const ACharacter* MyCharacter = GetCharacter();
	if (CameraMount && MyCharacter)
	{
		const float Target = CameraMountHeight - (MyCharacter->IsCrouched() ? CrouchCameraDrop : 0.f);
		FVector Location = CameraMount->GetRelativeLocation();
		if (!FMath::IsNearlyEqual(Location.Z, Target, 0.01))
		{
			Location.Z = FMath::FInterpTo(Location.Z, Target, DeltaTime, CrouchCameraSpeed);
			CameraMount->SetRelativeLocation(Location);
		}
	}
}

void AJamPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(InputComponent);
	if (!Input)
	{
		return;
	}
	if (InteractAction)
	{
		Input->BindAction(InteractAction, ETriggerEvent::Started, this, &AJamPlayerController::HandleInteract);
	}
	if (CycleAction)
	{
		Input->BindAction(CycleAction, ETriggerEvent::Triggered, this, &AJamPlayerController::HandleCycle);
	}
	if (JournalAction)
	{
		Input->BindAction(JournalAction, ETriggerEvent::Started, this, &AJamPlayerController::HandleJournal);
	}
	if (CrouchAction)
	{
		Input->BindAction(CrouchAction, ETriggerEvent::Started, this, &AJamPlayerController::HandleCrouch);
	}
	if (PauseAction)
	{
		Input->BindAction(PauseAction, ETriggerEvent::Started, this, &AJamPlayerController::HandlePause);
	}
}

void AJamPlayerController::HandleInteract()
{
	if (Screen == EJamScreen::Gameplay)
	{
		Interaction->TryInteract();
	}
	else if (Screen == EJamScreen::Completed)
	{
		RestartRun();
	}
	else if (Screen == EJamScreen::Document || Screen == EJamScreen::Journal)
	{
		CloseScreen();
	}
}

void AJamPlayerController::HandleCycle(const FInputActionValue& Value)
{
	const int32 Direction = Value.Get<float>() > 0.f ? -1 : 1;
	if (Screen == EJamScreen::Gameplay)
	{
		GetGameInstance()->GetSubsystem<UInventorySubsystem>()->CycleSelection(Direction);
	}
	else if (Screen == EJamScreen::Journal)
	{
		const TArray<UDocumentDefinition*> Documents = GetGameInstance()->GetSubsystem<UJournalSubsystem>()->GetDocuments();
		const int32 Index = Documents.Find(ShownDocument) + Direction;
		if (Documents.IsValidIndex(Index))
		{
			ShowScreen(EJamScreen::Journal, Documents[Index]);
		}
	}
}

void AJamPlayerController::HandleJournal()
{
	if (Screen == EJamScreen::Gameplay)
	{
		const TArray<UDocumentDefinition*> Documents = GetGameInstance()->GetSubsystem<UJournalSubsystem>()->GetDocuments();
		ShowScreen(EJamScreen::Journal, Documents.IsEmpty() ? nullptr : Documents.Last());
	}
	else if (Screen == EJamScreen::Document || Screen == EJamScreen::Journal)
	{
		CloseScreen();
	}
}

void AJamPlayerController::HandlePause()
{
	switch (Screen)
	{
	case EJamScreen::Gameplay:
		// Durante a viagem, pausar congelaria a tela preta.
		if (Menu && !GetGameInstance()->GetSubsystem<UTimelineSubsystem>()->IsTransitioning())
		{
			ShowScreen(EJamScreen::Paused);
		}
		break;
	case EJamScreen::Paused:
	case EJamScreen::Document:
	case EJamScreen::Journal:
		CloseScreen();
		break;
	case EJamScreen::Completed:
		ReturnToMainMenu();
		break;
	default:
		break;
	}
}

void AJamPlayerController::HandleCrouch()
{
	ACharacter* MyCharacter = GetCharacter();
	if (!MyCharacter || IsMoveInputIgnored())
	{
		return;
	}
	if (MyCharacter->IsCrouched())
	{
		MyCharacter->UnCrouch();
	}
	else
	{
		MyCharacter->Crouch();
	}
}

void AJamPlayerController::HandleDocumentOpened(UDocumentDefinition* Document)
{
	ShowScreen(EJamScreen::Document, Document);
}

void AJamPlayerController::HandleFactAdded(FGameplayTag Fact)
{
	if (Fact == JamTags::Game_Completed)
	{
		GetWorldTimerManager().SetTimer(CompletionTimer, FTimerDelegate::CreateWeakLambda(this, [this]
		{
			ShowScreen(EJamScreen::Completed);
		}), FMath::Max(CompletionDelay, 0.01f), false);
	}
}

void AJamPlayerController::HandlePeriodEvent(EJamPeriod Period)
{
	UpdateInputLock();
}

void AJamPlayerController::CloseScreen()
{
	ShowScreen(EJamScreen::Gameplay);
}

void AJamPlayerController::RestartRun()
{
	OpenRun(SkipMenuOption);
}

void AJamPlayerController::ReturnToMainMenu()
{
	OpenRun(FString());
}

void AJamPlayerController::OpenRun(const FString& Options)
{
	GetGameInstance()->GetSubsystem<UProgressSubsystem>()->ResetRun();
	UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)), true, Options);
}

void AJamPlayerController::ShowScreen(EJamScreen NewScreen, UDocumentDefinition* Document)
{
	Screen = NewScreen;
	ShownDocument = Document;
	UpdateInputLock();

	const bool bMenu = Screen == EJamScreen::MainMenu || Screen == EJamScreen::Paused;
	if (Menu)
	{
		Menu->ShowFor(Screen);
	}
	if (bMenu)
	{
		FInputModeGameAndUI Mode;
		Mode.SetHideCursorDuringCapture(false);
		Mode.SetWidgetToFocus(Menu->GetInitialFocus());
		SetInputMode(Mode);
	}
	else
	{
		SetInputMode(FInputModeGameOnly());
	}
	SetShowMouseCursor(bMenu);
	SetPause(Screen == EJamScreen::Paused);
	OnScreenChanged.Broadcast(Screen);
}

void AJamPlayerController::UpdateInputLock()
{
	const bool bLocked = Screen != EJamScreen::Gameplay || GetGameInstance()->GetSubsystem<UTimelineSubsystem>()->IsTransitioning();
	ResetIgnoreInputFlags();
	SetIgnoreMoveInput(bLocked);
	SetIgnoreLookInput(bLocked);
	Interaction->SetInteractionEnabled(!bLocked);
}
