#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "NativeGameplayTags.h"
#include "JamTypes.generated.h"

/** As tres epocas do quarto. */
UENUM(BlueprintType)
enum class EJamPeriod : uint8
{
	Cyberpunk,
	Devastation UMETA(DisplayName = "Devastacao"),
	Recovery UMETA(DisplayName = "Recuperacao")
};

/** O que esta na tela. Define tambem o que as teclas fazem. */
UENUM(BlueprintType)
enum class EJamScreen : uint8
{
	Gameplay,
	Document,
	Journal,
	Completed,
	MainMenu,
	Paused,
	Intro,
	Travel,
	Keypad
};

/** Condicao sobre o progresso: todos os fatos exigidos e nenhum dos bloqueados. */
USTRUCT(BlueprintType)
struct FJamCondition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jam")
	FGameplayTagContainer RequiredFacts;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jam")
	FGameplayTagContainer BlockedFacts;
};

UENUM()
enum class EJamSound : uint8
{
	None,
	Travel,
	Pickup,
	Success,
	Invalid,
	Puzzle,
	Safe,
	Focus,
	Confirm
};

/** Resposta de uma interacao. A UI mostra a mensagem; o objeto nao conhece a UI. */
USTRUCT(BlueprintType)
struct FJamInteractionResult
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jam")
	bool bSuccess = false;

	UPROPERTY()
	EJamSound SuccessSound = EJamSound::Success;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jam")
	FText Message;

	/** Tela que o objeto precisa para continuar (escolha de epoca, teclado). Gameplay: nenhuma. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jam")
	EJamScreen OpenScreen = EJamScreen::Gameplay;
};

/** Fatos usados pelo proprio codigo. Os de conteudo ficam em DefaultGameplayTags.ini. */
namespace JamTags
{
	JAM_HUBBERS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Period_Cyberpunk);
	JAM_HUBBERS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Period_Devastation);
	JAM_HUBBERS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Period_Recovery);
	JAM_HUBBERS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Game_SafeOpened);
	JAM_HUBBERS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Game_Completed);

	/** Fato que indica que a epoca esta desbloqueada. */
	JAM_HUBBERS_API FGameplayTag ForPeriod(EJamPeriod Period);
}
