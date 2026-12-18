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
	UPROPERTY(Config, EditAnywhere, Category = "Audio")
	TMap<EJamPeriod, TSoftObjectPtr<class USoundBase>> Ambience;

	UPROPERTY(Config, EditAnywhere, Category = "Audio")
	TMap<EJamSound, TSoftObjectPtr<USoundBase>> Sounds;

	UPROPERTY(Config, EditAnywhere, Category = "Audio", meta = (ClampMin = 0, ClampMax = 1))
	float AmbienceVolume = 0.34f;

	UPROPERTY(Config, EditAnywhere, Category = "Audio", meta = (ClampMin = 0, ClampMax = 1))
	float EffectsVolume = 0.58f;

	UPROPERTY(Config, EditAnywhere, Category = "Audio", meta = (ClampMin = 0, ClampMax = 1))
	float InterfaceVolume = 0.36f;

	/** Titulo no menu inicial. */
	UPROPERTY(Config, EditAnywhere, Category = "Jogo")
	FText GameTitle;

	/** Texto de abertura, um trecho por pausa. Vazio: comeca direto. */
	UPROPERTY(Config, EditAnywhere, Category = "Jogo", meta = (MultiLine = true))
	TArray<FText> IntroLines;

	UPROPERTY(Config, EditAnywhere, Category = "Jogo", meta = (ClampMin = 0.1, Units = "s"))
	float IntroPauseSeconds = 3.5f;

	/** Como cada epoca aparece na escolha da porta. */
	UPROPERTY(Config, EditAnywhere, Category = "Epocas")
	TMap<EJamPeriod, FText> PeriodNames;

	FText GetPeriodName(EJamPeriod Period) const
	{
		const FText* Name = PeriodNames.Find(Period);
		return Name ? *Name : UEnum::GetDisplayValueAsText(Period);
	}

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
