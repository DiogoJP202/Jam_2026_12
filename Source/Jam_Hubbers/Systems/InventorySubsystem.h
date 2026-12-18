#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "InventorySubsystem.generated.h"

class UItemDefinition;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FJamInventoryChanged);

/** Itens carregados e item selecionado. Item sem mais utilidade continua na lista, marcado como usado. */
UCLASS()
class JAM_HUBBERS_API UInventorySubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Adiciona e seleciona. Retorna false se for nulo ou repetido. */
	UFUNCTION(BlueprintCallable, Category = "Jam|Inventario")
	bool AddItem(UItemDefinition* Item);

	/** O item nao tem mais utilidade: ganha o X no HUD. */
	UFUNCTION(BlueprintCallable, Category = "Jam|Inventario")
	bool MarkUsed(UItemDefinition* Item);

	UFUNCTION(BlueprintPure, Category = "Jam|Inventario")
	bool HasItem(const UItemDefinition* Item) const { return Items.Contains(Item); }

	UFUNCTION(BlueprintPure, Category = "Jam|Inventario")
	bool IsUsed(const UItemDefinition* Item) const { return UsedItems.Contains(Item); }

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
