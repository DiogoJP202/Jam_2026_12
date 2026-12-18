#pragma once

#include "CoreMinimal.h"
#include "JamTypes.h"
#include "UObject/Interface.h"
#include "JamInteractable.generated.h"

UINTERFACE(BlueprintType)
class JAM_HUBBERS_API UJamInteractable : public UInterface
{
	GENERATED_BODY()
};

/** Qualquer ator (C++ ou Blueprint) que o jogador possa usar com E. */
class JAM_HUBBERS_API IJamInteractable
{
	GENERATED_BODY()

public:
	/** False: o objeto e ignorado pela mira (ex.: puzzle ja resolvido). */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Jam|Interacao")
	bool IsInteractionEnabled() const;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Jam|Interacao")
	FText GetInteractionPrompt() const;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Jam|Interacao")
	FJamInteractionResult Interact();
};
