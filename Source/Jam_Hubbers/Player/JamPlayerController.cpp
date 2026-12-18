#include "Player/JamPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundBase.h"
#include "Jam_Hubbers.h"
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
#include "Interaction/JamObjects.h"
#include "JamSettings.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Systems/InventorySubsystem.h"
#include "Systems/JournalSubsystem.h"
#include "Systems/ProgressSubsystem.h"
#include "Systems/TimelineSubsystem.h"
#include "Testing/JamSmokeTest.h"
#include "TimerManager.h"
#include "UI/JamChoiceWidgets.h"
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
	TravelClass = UJamTravelWidget::StaticClass();
	KeypadClass = UJamKeypadWidget::StaticClass();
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
	Interaction->OnFeedback.AddDynamic(this, &AJamPlayerController::HandleFeedback);
	Timeline->OnTransitionStarted.AddDynamic(this, &AJamPlayerController::HandlePeriodEvent);
	Timeline->OnTransitionFinished.AddDynamic(this, &AJamPlayerController::HandlePeriodEvent);

	if (HUDClass)
	{
		CreateWidget<UUserWidget>(this, HUDClass)->AddToViewport();
	}
	for (const TSubclassOf<UJamButtonWidget>& WidgetClass : { MenuClass, TravelClass, KeypadClass })
	{
		if (WidgetClass)
		{
			UJamButtonWidget* Widget = CreateWidget<UJamButtonWidget>(this, WidgetClass);
			Widget->AddToViewport(10);
			ButtonScreens.Add(Widget);
		}
	}
	Timeline->OnPeriodChanged.AddDynamic(this, &AJamPlayerController::StartAmbience);
	Timeline->OnTransitionStarted.AddDynamic(this, &AJamPlayerController::StartTravelSound);
	Timeline->StartInWorld();
	ShowScreen(MenuClass && !GetWorld()->URL.HasOption(SkipMenuOption) ? EJamScreen::MainMenu : EJamScreen::Gameplay);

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
	InputComponent->BindKey(EKeys::LeftMouseButton, IE_Pressed, this, &AJamPlayerController::HandleIntroClick).bConsumeInput = false;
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

void AJamPlayerController::HandleIntroClick()
{
	if (Screen == EJamScreen::Intro)
	{
		AdvanceIntro(true);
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
	else if (Screen == EJamScreen::Intro)
	{
		AdvanceIntro(true);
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
		if (MenuClass && !GetGameInstance()->GetSubsystem<UTimelineSubsystem>()->IsTransitioning())
		{
			ShowScreen(EJamScreen::Paused);
		}
		break;
	case EJamScreen::Paused:
	case EJamScreen::Document:
	case EJamScreen::Journal:
	case EJamScreen::Intro:
	case EJamScreen::Travel:
	case EJamScreen::Keypad:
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

void AJamPlayerController::PlayFeedback(EJamSound Sound)
{
	const UJamSettings* Settings = GetDefault<UJamSettings>();
	const TSoftObjectPtr<USoundBase>* Clip = Settings->Sounds.Find(Sound);
	if (Clip && !Clip->IsNull())
	{
		if (USoundBase* Audio = Clip->LoadSynchronous())
		{
			const bool bUI = Sound == EJamSound::Focus || Sound == EJamSound::Confirm;
			UGameplayStatics::PlaySound2D(this, Audio, bUI ? Settings->InterfaceVolume : Settings->EffectsVolume);
			UE_LOG(LogJam, Verbose, TEXT("Audio: %s"), *Audio->GetName());
		}
	}
}

void AJamPlayerController::StartTravelSound(EJamPeriod Period)
{
	if (IsValid(ActiveAmbience))
	{
		ActiveAmbience->FadeOut(GetDefault<UJamSettings>()->FadeSeconds, 0.f);
	}
	PlayFeedback(EJamSound::Travel);
}

void AJamPlayerController::StartAmbience(EJamPeriod Period)
{
	if (IsValid(ActiveAmbience))
	{
		ActiveAmbience->Stop();
		ActiveAmbience = nullptr;
	}
	const UJamSettings* Settings = GetDefault<UJamSettings>();
	const TSoftObjectPtr<USoundBase>* Clip = Settings->Ambience.Find(Period);
	if (Clip && !Clip->IsNull())
	{
		if (USoundBase* Audio = Clip->LoadSynchronous())
		{
			ActiveAmbience = UGameplayStatics::SpawnSound2D(this, Audio, Settings->AmbienceVolume);
			UE_LOG(LogJam, Verbose, TEXT("Ambiente: %s"), *Audio->GetName());
		}
	}
}

void AJamPlayerController::HandleFeedback(FJamInteractionResult Result)
{
	if (Result.OpenScreen == EJamScreen::Gameplay)
	{
		PlayFeedback(Result.bSuccess ? Result.SuccessSound : EJamSound::Invalid);
	}
	else
	{
		// Abrir a tela solta o foco: guarda o alvo antes.
		KeypadTarget = Cast<ASafeInteractable>(Interaction->GetFocusedActor());
		ShowScreen(Result.OpenScreen);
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

void AJamPlayerController::StartRun()
{
	IntroLinesShown = 0;
	AdvanceIntro(true);
}

void AJamPlayerController::AdvanceIntro(bool bByPlayer)
{
	const UJamSettings* Settings = GetDefault<UJamSettings>();
	if (IntroLinesShown < Settings->IntroLines.Num())
	{
		++IntroLinesShown;
		ShowScreen(EJamScreen::Intro);
		GetWorldTimerManager().SetTimer(IntroTimer, FTimerDelegate::CreateWeakLambda(this, [this]
		{
			AdvanceIntro(false);
		}), Settings->IntroPauseSeconds, false);
	}
	else if (bByPlayer)
	{
		CloseScreen();
	}
}

FText AJamPlayerController::GetIntroText() const
{
	const TArray<FText>& Lines = GetDefault<UJamSettings>()->IntroLines;
	return FText::Join(INVTEXT("\n\n"), TArray<FText>(Lines.GetData(), FMath::Min(IntroLinesShown, Lines.Num())));
}

void AJamPlayerController::TravelTo(EJamPeriod Period)
{
	CloseScreen();
	GetGameInstance()->GetSubsystem<UTimelineSubsystem>()->RequestTransition(Period);
}

bool AJamPlayerController::SubmitCode(const FString& Entered)
{
	const FJamInteractionResult Result = KeypadTarget.IsValid() ? KeypadTarget->SubmitCode(Entered) : FJamInteractionResult();
	if (Result.bSuccess)
	{
		CloseScreen();
		Interaction->OnFeedback.Broadcast(Result);
	}
	else
	{
		PlayFeedback(EJamSound::Invalid);
	}
	return Result.bSuccess;
}

int32 AJamPlayerController::GetCodeLength() const
{
	return KeypadTarget.IsValid() ? KeypadTarget->Code.Len() : 0;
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

	if (Screen != EJamScreen::Intro)
	{
		GetWorldTimerManager().ClearTimer(IntroTimer);
	}

	TSharedPtr<SWidget> Focus;
	for (UJamButtonWidget* Widget : ButtonScreens)
	{
		Widget->ShowFor(Screen);
		if (const TSharedPtr<SWidget> Button = Widget->GetInitialFocus())
		{
			Focus = Button;
		}
	}
	if (Focus)
	{
		FInputModeGameAndUI Mode;
		Mode.SetHideCursorDuringCapture(false);
		Mode.SetWidgetToFocus(Focus);
		SetInputMode(Mode);
	}
	else
	{
		SetInputMode(FInputModeGameOnly());
	}
	SetShowMouseCursor(Focus.IsValid());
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
