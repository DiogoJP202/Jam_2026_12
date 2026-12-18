#include "Testing/JamSmokeTest.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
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

	constexpr double StepTimeout = 20.0;

	/** Segunda passagem pelo mapa, depois do reinicio. */
	bool bRestarted = false;
}

void UJamSmokeTest::BeginPlay()
{
	Super::BeginPlay();
	StepStartTime = FPlatformTime::Seconds();
	GetWorld()->GetTimerManager().SetTimer(Timer, this, &UJamSmokeTest::Advance, 0.4f, true, 2.f);
}

AJamPlayerController* UJamSmokeTest::GetPlayer() const
{
	return CastChecked<AJamPlayerController>(GetOwner());
}

bool UJamSmokeTest::AimAt(FName ActorTag) const
{
	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		if (It->ActorHasTag(ActorTag))
		{
			const FVector Target = It->GetComponentsBoundingBox().GetCenter();
			APawn* Pawn = GetPlayer()->GetPawn();
			FVector Position = Target + It->GetActorForwardVector() * 130.f;
			Position.Z = Pawn->GetActorLocation().Z;
			Pawn->SetActorLocation(Position, false, nullptr, ETeleportType::TeleportPhysics);

			FVector Eye;
			FRotator Unused;
			GetPlayer()->GetPlayerViewPoint(Eye, Unused);
			Eye.X = Position.X;
			Eye.Y = Position.Y;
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

	if (Step == UE_ARRAY_COUNT(Steps))
	{
		if (Player->GetScreen() == EJamScreen::Completed)
		{
			Screenshot(TEXT("Final"));
			bRestarted = true;
			GetWorld()->GetTimerManager().SetTimer(Timer, Player, &AJamPlayerController::RestartRun, 1.f, false);
		}
		return;
	}

	const FSmokeStep& Current = Steps[Step];
	if (!bAimed)
	{
		// Se a interacao anterior abriu um documento, fecha antes de seguir.
		if (Player->GetScreen() == EJamScreen::Document)
		{
			Screenshot(TEXT("Documento"));
			Player->CloseScreen();
			return;
		}
		if (!AimAt(Current.Target))
		{
			Finish(false, FString::Printf(TEXT("ator com a tag %s nao encontrado"), Current.Target));
			return;
		}
		bAimed = true;
		return;
	}

	if (StepStartTime > 0.0 && !Player->GetInteraction()->GetFocusedActor())
	{
		Finish(false, FString::Printf(TEXT("%s nao entrou na mira"), Current.Target));
		return;
	}

	Screenshot(*FString::Printf(TEXT("Passo%02d"), Step));
	Player->GetInteraction()->TryInteract();

	const FGameplayTag Fact = Current.ExpectedFact ? FGameplayTag::RequestGameplayTag(Current.ExpectedFact, false) : FGameplayTag();
	const bool bFactOk = !Current.ExpectedFact || Progress->HasFact(Fact);
	if (!bFactOk || Timeline->GetCurrentPeriod() != Current.ExpectedPeriod)
	{
		Finish(false, FString::Printf(TEXT("%s: fato ou epoca inesperados"), Current.Target));
		return;
	}
	UE_LOG(LogJam, Display, TEXT("JAMSMOKE passo %d ok: %s"), Step, Current.Target);
	++Step;
	bAimed = false;
	StepStartTime = FPlatformTime::Seconds();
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
