#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "InventorySubsystem.generated.h"

class UItemDefinition;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FJamInventoryChanged);

/** Itens carregados, item selecionado e itens ja usados. */
UCLASS()
class JAM_HUBBERS_API UInventorySubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Adiciona e seleciona. Retorna false se for nulo, repetido ou ja usado. */
	UFUNCTION(BlueprintCallable, Category = "Jam|Inventario")
	bool AddItem(UItemDefinition* Item);

	/** Remove do inventario e marca como usado. */
	UFUNCTION(BlueprintCallable, Category = "Jam|Inventario")
	bool ConsumeItem(UItemDefinition* Item);

	UFUNCTION(BlueprintPure, Category = "Jam|Inventario")
	bool HasItem(const UItemDefinition* Item) const { return Items.Contains(Item); }

	UFUNCTION(BlueprintPure, Category = "Jam|Inventario")
	bool WasUsed(const UItemDefinition* Item) const { return UsedItems.Contains(Item); }

	/** Direction > 0 avanca, < 0 volta. Da a volta nas pontas. */
	UFUNCTION(BlueprintCallable, Category = "Jam|Inventario")
	void CycleSelection(int32 Direction);

	UFUNCTION(BlueprintPure, Category = "Jam|Inventario")
	UItemDefinition* GetSelectedItem() const;

	UFUNCTION(BlueprintPure, Category = "Jam|Inventario")
	int32 GetSelectedIndex() const { return SelectedIndex; }

	UFUNCTION(BlueprintPure, Category = "Jam|Inventario")
	TArray<UItemDefinition*> GetItems() const;

	/** Conteudo ou selecao mudou. */
	UPROPERTY(BlueprintAssignable, Category = "Jam|Inventario")
	FJamInventoryChanged OnInventoryChanged;

private:
	UFUNCTION()
	void HandleRunReset();

	UPROPERTY()
	TArray<TObjectPtr<UItemDefinition>> Items;

	UPROPERTY()
	TArray<TObjectPtr<UItemDefinition>> UsedItems;

	int32 SelectedIndex = INDEX_NONE;
};
