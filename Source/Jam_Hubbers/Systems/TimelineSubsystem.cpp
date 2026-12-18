#include "Systems/TimelineSubsystem.h"
#include "Camera/PlayerCameraManager.h"
#include "Engine/GameInstance.h"
#include "Engine/LevelStreaming.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "JamSettings.h"
#include "Jam_Hubbers.h"
#include "Kismet/GameplayStatics.h"
#include "Systems/ProgressSubsystem.h"
#include "TimerManager.h"

namespace
{
	constexpr float PollInterval = 0.05f;
	constexpr double SwapTimeout = 15.0;
	const EJamPeriod AllPeriods[] = { EJamPeriod::Cyberpunk, EJamPeriod::Devastation, EJamPeriod::Recovery };
}

void UTimelineSubsystem::StartInWorld()
{
	const UJamSettings* Settings = GetDefault<UJamSettings>();
	UnlockPeriod(Settings->StartingPeriod);
	for (const EJamPeriod Period : Settings->InitiallyUnlocked)
	{
		UnlockPeriod(Period);
	}

	CurrentPeriod = Settings->StartingPeriod;
	bTransitioning = true;
	Fade(1.f, 1.f, 0.f);
	BeginSwap();
}

bool UTimelineSubsystem::IsPeriodUnlocked(EJamPeriod Period) const
{
	return GetGameInstance()->GetSubsystem<UProgressSubsystem>()->HasFact(JamTags::ForPeriod(Period));
}

TArray<EJamPeriod> UTimelineSubsystem::GetDestinations() const
{
	TArray<EJamPeriod> Result;
	for (const EJamPeriod Period : AllPeriods)
	{
		if (Period != CurrentPeriod && IsPeriodUnlocked(Period))
		{
			Result.Add(Period);
		}
	}
	return Result;
}

void UTimelineSubsystem::UnlockPeriod(EJamPeriod Period)
{
	GetGameInstance()->GetSubsystem<UProgressSubsystem>()->AddFact(JamTags::ForPeriod(Period));
}

bool UTimelineSubsystem::RequestTransition(EJamPeriod Period)
{
	if (bTransitioning || Period == CurrentPeriod || !IsPeriodUnlocked(Period))
	{
		return false;
	}

	bTransitioning = true;
	CurrentPeriod = Period;
	OnTransitionStarted.Broadcast(Period);

	const float FadeSeconds = FMath::Max(GetDefault<UJamSettings>()->FadeSeconds, 0.01f);
	Fade(0.f, 1.f, FadeSeconds);
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &UTimelineSubsystem::BeginSwap, FadeSeconds, false);
	return true;
}

void UTimelineSubsystem::BeginSwap()
{
	for (const EJamPeriod Period : AllPeriods)
	{
		if (ULevelStreaming* Level = FindLevel(Period))
		{
			Level->SetShouldBeLoaded(true);
			Level->SetShouldBeVisible(Period == CurrentPeriod);
		}
		else
		{
			UE_LOG(LogJam, Warning, TEXT("Sublevel da epoca %s nao encontrado. Confira Project Settings > Jam e a janela Levels."),
				*UEnum::GetValueAsString(Period));
		}
	}
	SwapStartTime = FPlatformTime::Seconds();
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &UTimelineSubsystem::PollSwap, PollInterval, true);
}

void UTimelineSubsystem::PollSwap()
{
	bool bReady = true;
	for (const EJamPeriod Period : AllPeriods)
	{
		const ULevelStreaming* Level = FindLevel(Period);
		bReady &= !Level || Level->IsLevelVisible() == (Period == CurrentPeriod);
	}

	if (!bReady)
	{
		if (FPlatformTime::Seconds() - SwapStartTime < SwapTimeout)
		{
			return;
		}
		UE_LOG(LogJam, Error, TEXT("A troca de epoca passou de %.0f s; seguindo mesmo assim."), SwapTimeout);
	}

	UE_LOG(LogJam, Log, TEXT("Epoca atual: %s"), *UEnum::GetValueAsString(CurrentPeriod));
	OnPeriodChanged.Broadcast(CurrentPeriod);
	const float HoldSeconds = FMath::Max(GetDefault<UJamSettings>()->HoldSeconds, 0.01f);
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &UTimelineSubsystem::FinishSwap, HoldSeconds, false);
}

void UTimelineSubsystem::FinishSwap()
{
	bTransitioning = false;
	Fade(1.f, 0.f, GetDefault<UJamSettings>()->FadeSeconds);
	OnTransitionFinished.Broadcast(CurrentPeriod);
}

ULevelStreaming* UTimelineSubsystem::FindLevel(EJamPeriod Period) const
{
	const TSoftObjectPtr<UWorld>* Level = GetDefault<UJamSettings>()->PeriodLevels.Find(Period);
	return Level && !Level->IsNull()
		? UGameplayStatics::GetStreamingLevel(GetWorld(), FName(*Level->GetLongPackageName()))
		: nullptr;
}

void UTimelineSubsystem::Fade(float From, float To, float Seconds) const
{
	const APlayerController* Player = GetGameInstance()->GetFirstLocalPlayerController();
	if (Player && Player->PlayerCameraManager)
	{
		Player->PlayerCameraManager->StartCameraFade(From, To, Seconds, FLinearColor::Black, false, true);
	}
}
