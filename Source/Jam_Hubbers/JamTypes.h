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

/** Resposta de uma interacao. A UI mostra a mensagem; o objeto nao conhece a UI. */
USTRUCT(BlueprintType)
struct FJamInteractionResult
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jam")
	bool bSuccess = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jam")
	FText Message;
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
