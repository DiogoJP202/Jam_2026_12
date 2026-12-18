#include "Systems/InventorySubsystem.h"
#include "Data/ItemDefinition.h"
#include "Systems/ProgressSubsystem.h"

void UInventorySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	UProgressSubsystem* Progress = Collection.InitializeDependency<UProgressSubsystem>();
	Progress->OnRunReset.AddDynamic(this, &UInventorySubsystem::HandleRunReset);
}

bool UInventorySubsystem::AddItem(UItemDefinition* Item)
{
	if (!Item || Items.Contains(Item) || UsedItems.Contains(Item))
	{
		return false;
	}
	SelectedIndex = Items.Add(Item);
	OnInventoryChanged.Broadcast();
	return true;
}

bool UInventorySubsystem::ConsumeItem(UItemDefinition* Item)
{
	const int32 Index = Items.Find(Item);
	if (Index == INDEX_NONE)
	{
		return false;
	}
	Items.RemoveAt(Index);
	UsedItems.Add(Item);

	// Mantem a selecao no mesmo item quando outro e removido.
	if (Index < SelectedIndex)
	{
		--SelectedIndex;
	}
	SelectedIndex = FMath::Min(SelectedIndex, Items.Num() - 1);
	OnInventoryChanged.Broadcast();
	return true;
}

void UInventorySubsystem::CycleSelection(int32 Direction)
{
	if (Items.Num() < 2 || Direction == 0)
	{
		return;
	}
	SelectedIndex = (SelectedIndex + FMath::Sign(Direction) + Items.Num()) % Items.Num();
	OnInventoryChanged.Broadcast();
}

UItemDefinition* UInventorySubsystem::GetSelectedItem() const
{
	return Items.IsValidIndex(SelectedIndex) ? Items[SelectedIndex].Get() : nullptr;
}

TArray<UItemDefinition*> UInventorySubsystem::GetItems() const
{
	return ObjectPtrDecay(Items);
}

void UInventorySubsystem::HandleRunReset()
{
	Items.Reset();
	UsedItems.Reset();
	SelectedIndex = INDEX_NONE;
	OnInventoryChanged.Broadcast();
}
