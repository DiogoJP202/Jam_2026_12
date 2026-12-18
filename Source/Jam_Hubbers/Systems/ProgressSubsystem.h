#pragma once

#include "CoreMinimal.h"
#include "JamTypes.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ProgressSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FJamFactAdded, FGameplayTag, Fact);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FJamRunReset);

/** Fonte de verdade do progresso: um conjunto de fatos (Gameplay Tags). */
UCLASS()
class JAM_HUBBERS_API UProgressSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** Registra o fato. Retorna false se for invalido ou ja existir. */
	UFUNCTION(BlueprintCallable, Category = "Jam|Progresso")
	bool AddFact(FGameplayTag Fact);

	UFUNCTION(BlueprintCallable, Category = "Jam|Progresso")
	void AddFacts(const FGameplayTagContainer& NewFacts);

	UFUNCTION(BlueprintPure, Category = "Jam|Progresso")
	bool HasFact(FGameplayTag Fact) const { return Facts.HasTagExact(Fact); }

	UFUNCTION(BlueprintPure, Category = "Jam|Progresso")
	bool MeetsCondition(const FJamCondition& Condition) const;

	UFUNCTION(BlueprintPure, Category = "Jam|Progresso")
	FGameplayTagContainer GetFacts() const { return Facts; }

	/** Nova partida: limpa progresso, inventario e diario (os outros subsistemas escutam OnRunReset). */
	UFUNCTION(BlueprintCallable, Category = "Jam|Progresso")
	void ResetRun();

	UPROPERTY(BlueprintAssignable, Category = "Jam|Progresso")
	FJamFactAdded OnFactAdded;

	UPROPERTY(BlueprintAssignable, Category = "Jam|Progresso")
	FJamRunReset OnRunReset;

private:
	UPROPERTY()
	FGameplayTagContainer Facts;
};
