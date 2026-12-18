#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "JamTypes.h"
#include "JamSettings.generated.h"

/** Project Settings > Game > Jam. Salvo em Config/DefaultGame.ini. */
UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Jam"))
class JAM_HUBBERS_API UJamSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	/** Titulo no menu inicial. */
	UPROPERTY(Config, EditAnywhere, Category = "Jogo")
	FText GameTitle;

	/** Sublevel de cada epoca. Precisa tambem estar na janela Levels do mapa persistente. */
	UPROPERTY(Config, EditAnywhere, Category = "Epocas")
	TMap<EJamPeriod, TSoftObjectPtr<UWorld>> PeriodLevels;

	UPROPERTY(Config, EditAnywhere, Category = "Epocas")
	EJamPeriod StartingPeriod = EJamPeriod::Cyberpunk;

	/** Epocas liberadas desde o inicio, alem da inicial. */
	UPROPERTY(Config, EditAnywhere, Category = "Epocas")
	TArray<EJamPeriod> InitiallyUnlocked;

	UPROPERTY(Config, EditAnywhere, Category = "Transicao", meta = (ClampMin = 0))
	float FadeSeconds = 0.4f;

	/** Tempo extra de tela preta depois da troca, para a iluminacao estabilizar. */
	UPROPERTY(Config, EditAnywhere, Category = "Transicao", meta = (ClampMin = 0))
	float HoldSeconds = 0.3f;
};
