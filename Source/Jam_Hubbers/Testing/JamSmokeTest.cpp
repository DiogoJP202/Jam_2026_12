#include "Testing/JamSmokeTest.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Character.h"
#include "GenericPlatform/GenericPlatformInputDeviceMapper.h"
#include "InputKeyEventArgs.h"
#include "Interaction/InteractionComponent.h"
#include "Jam_Hubbers.h"
#include "Player/JamPlayerController.h"
#include "Systems/InventorySubsystem.h"
#include "Systems/JournalSubsystem.h"
#include "Systems/ProgressSubsystem.h"
#include "Systems/TimelineSubsystem.h"
#include "TimerManager.h"
#include "UnrealClient.h"

namespace
{
	struct FSmokeStep
	{
		/** Actor Tag do alvo. */
		const TCHAR* Target;
		/** Fato que deve existir depois. Nulo: a interacao deve falhar. */
		const TCHAR* ExpectedFact;
		/** Epoca esperada ao terminar. */
		EJamPeriod ExpectedPeriod;
	};

	const FSmokeStep Steps[] =
	{
		{ TEXT("Slice.Safe"), nullptr, EJamPeriod::Cyberpunk },
		{ TEXT("Slice.DoorToDevastation"), nullptr, EJamPeriod::Cyberpunk },
		{ TEXT("Slice.Panel"), nullptr, EJamPeriod::Cyberpunk },
		{ TEXT("Slice.Note"), TEXT("Doc.Teste.Nota"), EJamPeriod::Cyberpunk },
		{ TEXT("Slice.DoorToDevastation"), TEXT("Period.Devastation"), EJamPeriod::Devastation },
		{ TEXT("Slice.Fuse"), TEXT("Item.Teste.Fusivel"), EJamPeriod::Devastation },
		{ TEXT("Slice.DoorBackFromDevastation"), TEXT("Period.Cyberpunk"), EJamPeriod::Cyberpunk },
		{ TEXT("Slice.DoorToRecovery"), TEXT("Period.Recovery"), EJamPeriod::Recovery },
		{ TEXT("Slice.DoorBackFromRecovery"), TEXT("Period.Cyberpunk"), EJamPeriod::Cyberpunk },
		{ TEXT("Slice.Panel"), TEXT("Puzzle.Teste.Painel"), EJamPeriod::Cyberpunk },
		{ TEXT("Slice.Safe"), TEXT("Game.Completed"), EJamPeriod::Cyberpunk },
	};

	/** Teclas conferidas antes da slice, na ordem: diario abre, fecha, agacha, levanta, anda. */
	const FKey KeyChecks[] = { EKeys::Tab, EKeys::Tab, EKeys::LeftControl, EKeys::LeftControl, EKeys::W };

	constexpr double StepTimeout = 20.0;

	/** Segunda passagem pelo mapa, depois do reinicio. */
	bool bRestarted = false;
}

void UJamSmokeTest::BeginPlay()
{
	Super::BeginPlay();
	StepStartTime = FPlatformTime::Seconds();
	// Uma vez por quadro: depois de um engasgo, o timer dispararia varias vezes antes de o input ser processado.
	FTimerManagerTimerParameters Parameters;
	Parameters.bLoop = true;
	Parameters.bMaxOncePerFrame = true;
	Parameters.FirstDelay = 2.f;
	GetWorld()->GetTimerManager().SetTimer(Timer, this, &UJamSmokeTest::Advance, 0.25f, Parameters);
}

AJamPlayerController* UJamSmokeTest::GetPlayer() const
{
	return CastChecked<AJamPlayerController>(GetOwner());
}

bool UJamSmokeTest::AimAt(FName ActorTag, bool bTeleport) const
{
	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		if (It->ActorHasTag(ActorTag))
		{
			const FVector Target = It->GetComponentsBoundingBox().GetCenter();
			if (bTeleport)
			{
				APawn* Pawn = GetPlayer()->GetPawn();
				FVector Position = Target + It->GetActorForwardVector() * 130.f;
				Position.Z = Pawn->GetActorLocation().Z;
				Pawn->SetActorLocation(Position, false, nullptr, ETeleportType::TeleportPhysics);
			}

			FVector Eye;
			FRotator Unused;
			GetPlayer()->GetPlayerViewPoint(Eye, Unused);
			GetPlayer()->SetControlRotation((Target - Eye).Rotation());
			return true;
		}
	}
	return false;
}

void UJamSmokeTest::Advance()
{
	const UGameInstance* Game = GetWorld()->GetGameInstance();
	const UProgressSubsystem* Progress = Game->GetSubsystem<UProgressSubsystem>();
	const UTimelineSubsystem* Timeline = Game->GetSubsystem<UTimelineSubsystem>();
	AJamPlayerController* Player = GetPlayer();

	if (FPlatformTime::Seconds() - StepStartTime > StepTimeout)
	{
		Finish(false, FString::Printf(TEXT("tempo esgotado no passo %d"), Step));
		return;
	}
	if (HeldKey.IsValid())
	{
		ReleaseKey();
		return;
	}
	if (Timeline->IsTransitioning() || !Player->GetPawn())
	{
		return;
	}
	if (bRestarted)
	{
		const bool bClean = Progress->GetFacts().Num() == 1
			&& Progress->HasFact(JamTags::Period_Cyberpunk)
			&& Game->GetSubsystem<UInventorySubsystem>()->GetItems().IsEmpty()
			&& Game->GetSubsystem<UJournalSubsystem>()->GetDocuments().IsEmpty();
		Finish(bClean, bClean ? TEXT("slice completa e reinicio limpo") : TEXT("o reinicio nao limpou o estado"));
		return;
	}

	if (KeyCheck <= UE_ARRAY_COUNT(KeyChecks))
	{
		const ACharacter* Character = Player->GetCharacter();
		const bool bOk = KeyCheck == 0
			|| (KeyCheck == 1 && Player->GetScreen() == EJamScreen::Journal)
			|| (KeyCheck == 2 && Player->GetScreen() == EJamScreen::Gameplay)
			|| (KeyCheck == 3 && Character->IsCrouched())
			|| (KeyCheck == 4 && !Character->IsCrouched())
			|| (KeyCheck == 5 && FVector::Dist2D(KeyCheckLocation, Character->GetActorLocation()) > 10.f);
		if (!bOk)
		{
			Finish(false, FString::Printf(TEXT("a tecla %s nao teve efeito (conferencia %d)"), *KeyChecks[KeyCheck - 1].ToString(), KeyCheck));
			return;
		}
		if (KeyCheck < UE_ARRAY_COUNT(KeyChecks))
		{
			KeyCheckLocation = Character->GetActorLocation();
			PressKey(KeyChecks[KeyCheck]);
		}
		else
		{
			UE_LOG(LogJam, Display, TEXT("JAMSMOKE teclas Tab, Ctrl e W ok"));
		}
		++KeyCheck;
		return;
	}

	if (Step == UE_ARRAY_COUNT(Steps))	{
		if (Player->GetScreen() == EJamScreen::Completed)
		{
			Screenshot(TEXT("Final"));
			bRestarted = true;
			PressKey(EKeys::E);
		}
		return;
	}

	const FSmokeStep& Current = Steps[Step];
	if (AimTicks == 0)
	{
		// Se a interacao anterior abriu um documento, fecha antes de seguir.
		if (Player->GetScreen() == EJamScreen::Document)
		{
			Screenshot(TEXT("Documento"));
			PressKey(EKeys::E);
			return;
		}
		if (!AimAt(Current.Target, true))
		{
			Finish(false, FString::Printf(TEXT("ator com a tag %s nao encontrado"), Current.Target));
			return;
		}
		++AimTicks;
		return;
	}
	// A camera se desloca com a rotacao: corrige a mira mais duas vezes antes de interagir.
	if (AimTicks < 3)
	{
		AimAt(Current.Target, false);
		++AimTicks;
		return;
	}

	if (AimTicks == 3)
	{
		if (!Player->GetInteraction()->GetFocusedActor())
		{
			Finish(false, FString::Printf(TEXT("%s nao entrou na mira"), Current.Target));
			return;
		}
		Screenshot(*FString::Printf(TEXT("Passo%02d"), Step));
		PressKey(EKeys::E);
		++AimTicks;
		return;
	}

	const FGameplayTag Fact = Current.ExpectedFact ? FGameplayTag::RequestGameplayTag(Current.ExpectedFact, false) : FGameplayTag();
	const bool bFactOk = !Current.ExpectedFact || Progress->HasFact(Fact);
	if (!bFactOk || Timeline->GetCurrentPeriod() != Current.ExpectedPeriod)
	{
		Finish(false, FString::Printf(TEXT("%s: fato ou epoca inesperados"), Current.Target));
		return;
	}
	UE_LOG(LogJam, Display, TEXT("JAMSMOKE passo %d ok: %s"), Step, Current.Target);
	++Step;
	AimTicks = 0;
	StepStartTime = FPlatformTime::Seconds();
}

void UJamSmokeTest::PressKey(const FKey& Key)
{
	HeldKey = Key;
	GetPlayer()->InputKey(FInputKeyEventArgs(nullptr, IPlatformInputDeviceMapper::Get().GetDefaultInputDevice(), Key, IE_Pressed, FPlatformTime::Cycles64()));
}

void UJamSmokeTest::ReleaseKey()
{
	if (HeldKey.IsValid())
	{
		GetPlayer()->InputKey(FInputKeyEventArgs(nullptr, IPlatformInputDeviceMapper::Get().GetDefaultInputDevice(), HeldKey, IE_Released, FPlatformTime::Cycles64()));
		HeldKey = FKey();
	}
}

void UJamSmokeTest::Screenshot(const TCHAR* Name) const
{
	FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir() / TEXT("JamSmoke") / Name, true, false);
}

void UJamSmokeTest::Finish(bool bPassed, const FString& Reason)
{
	GetWorld()->GetTimerManager().ClearTimer(Timer);
	UE_LOG(LogJam, Display, TEXT("JAMSMOKE RESULT: %s (%s)"), bPassed ? TEXT("PASS") : TEXT("FAIL"), *Reason);
	GLog->Flush();
	FPlatformMisc::RequestExitWithStatus(false, bPassed ? 0 : 1);
}
