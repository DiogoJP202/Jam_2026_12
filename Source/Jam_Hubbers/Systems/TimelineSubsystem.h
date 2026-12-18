#pragma once

#include "CoreMinimal.h"
#include "JamTypes.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "TimelineSubsystem.generated.h"

class ULevelStreaming;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FJamPeriodEvent, EJamPeriod, Period);

/**
 * Epoca atual e viagem no tempo.
 * As tres epocas sao sublevels sempre carregados; viajar so alterna a visibilidade, escondida por um fade.
 */
UCLASS()
class JAM_HUBBERS_API UTimelineSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** Chamado pelo PlayerController quando o mapa comeca. Mostra a epoca inicial. */
	void StartInWorld();

	UFUNCTION(BlueprintPure, Category = "Jam|Epocas")
	EJamPeriod GetCurrentPeriod() const { return CurrentPeriod; }

	UFUNCTION(BlueprintPure, Category = "Jam|Epocas")
	bool IsTransitioning() const { return bTransitioning; }

	UFUNCTION(BlueprintPure, Category = "Jam|Epocas")
	bool IsPeriodUnlocked(EJamPeriod Period) const;

	/** Epocas para onde da para viajar agora: conhecidas, menos a atual. */
	UFUNCTION(BlueprintPure, Category = "Jam|Epocas")
	TArray<EJamPeriod> GetDestinations() const;

	UFUNCTION(BlueprintCallable, Category = "Jam|Epocas")
	void UnlockPeriod(EJamPeriod Period);

	/** Inicia a viagem. Retorna false se a epoca estiver bloqueada, for a atual ou houver transicao em curso. */
	UFUNCTION(BlueprintCallable, Category = "Jam|Epocas")
	bool RequestTransition(EJamPeriod Period);

	/** A viagem comecou (tela ainda visivel). */
	UPROPERTY(BlueprintAssignable, Category = "Jam|Epocas")
	FJamPeriodEvent OnTransitionStarted;

	/** A nova epoca ja esta visivel, com a tela ainda preta. */
	UPROPERTY(BlueprintAssignable, Category = "Jam|Epocas")
	FJamPeriodEvent OnPeriodChanged;

	/** A tela comeca a clarear e o jogador recupera o controle. */
	UPROPERTY(BlueprintAssignable, Category = "Jam|Epocas")
	FJamPeriodEvent OnTransitionFinished;

private:
	void BeginSwap();
	void PollSwap();
	void FinishSwap();
	ULevelStreaming* FindLevel(EJamPeriod Period) const;
	void Fade(float From, float To, float Seconds) const;

	EJamPeriod CurrentPeriod = EJamPeriod::Cyberpunk;
	bool bTransitioning = false;
	double SwapStartTime = 0.0;
	FTimerHandle TimerHandle;
};
