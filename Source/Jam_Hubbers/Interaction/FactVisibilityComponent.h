#pragma once

#include "Components/ActorComponent.h"
#include "CoreMinimal.h"
#include "JamTypes.h"
#include "FactVisibilityComponent.generated.h"

/**
 * Mostra o ator so enquanto a condicao for verdadeira. Serve para qualquer ator do mapa:
 * e assim que uma acao em uma epoca muda o que existe em outra.
 */
UCLASS(ClassGroup = "Jam", meta = (BlueprintSpawnableComponent))
class JAM_HUBBERS_API UFactVisibilityComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam")
	FJamCondition VisibleWhen;

private:
	UFUNCTION()
	void HandleFactAdded(FGameplayTag Fact);
	void Refresh();

	/** Escondido por este componente, e nao por outro motivo (ex.: item ja coletado). */
	bool bHiddenHere = false;
};
