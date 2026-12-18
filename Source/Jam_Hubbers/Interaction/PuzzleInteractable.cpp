#include "Interaction/PuzzleInteractable.h"
#include "Components/StaticMeshComponent.h"
#include "Data/ItemDefinition.h"
#include "Engine/GameInstance.h"
#include "Jam_Hubbers.h"
#include "Systems/InventorySubsystem.h"
#include "Systems/ProgressSubsystem.h"

#define LOCTEXT_NAMESPACE "Jam"

APuzzleInteractable::APuzzleInteractable()
{
	PrimaryActorTick.bCanEverTick = false;
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	SetRootComponent(Mesh);
	FailMessage = LOCTEXT("DefaultFail", "Nada acontece.");
}

void APuzzleInteractable::BeginPlay()
{
	Super::BeginPlay();
	if (!GetSolvedFact().IsValid() && !bRepeatable)
	{
		UE_LOG(LogJam, Warning, TEXT("%s esta sem Solved Fact: nao podera ser condicao de outro puzzle."), *GetName());
	}
	if (IsSolved())
	{
		ApplySolvedState();
		OnSolved(true);
	}
}

bool APuzzleInteractable::IsSolved() const
{
	const FGameplayTag Fact = GetSolvedFact();
	return Fact.IsValid() ? GetSystem<UProgressSubsystem>()->HasFact(Fact) : bSolvedLocally;
}

bool APuzzleInteractable::IsInteractionEnabled_Implementation() const
{
	return !IsHidden() && (bRepeatable || !IsSolved());
}

FText APuzzleInteractable::GetInteractionPrompt_Implementation() const
{
	return Prompt.IsEmpty() ? LOCTEXT("DefaultPrompt", "Examinar") : Prompt;
}

FJamInteractionResult APuzzleInteractable::Interact_Implementation()
{
	FJamInteractionResult Result;
	if (!IsInteractionEnabled_Implementation())
	{
		return Result;
	}

	UProgressSubsystem* Progress = GetSystem<UProgressSubsystem>();
	UInventorySubsystem* Inventory = GetSystem<UInventorySubsystem>();
	const bool bHasItem = !RequiredItem || Inventory->GetSelectedItem() == RequiredItem;

	Result.Message = FailMessage;
	if (!bHasItem || !Progress->MeetsCondition(Condition) || !Execute(Result))
	{
		if (Result.OpenScreen == EJamScreen::Gameplay)
		{
			OnFailed();
		}
		return Result;
	}

	Result.bSuccess = true;
	Result.Message = SuccessMessage;

	const bool bFirstTime = !IsSolved();
	bSolvedLocally = true;
	if (bFirstTime)
	{
		if (RequiredItem && bLastItemUse)
		{
			Inventory->MarkUsed(RequiredItem);
		}
		Progress->AddFact(GetSolvedFact());
		Progress->AddFacts(GrantedFacts);
		ApplySolvedState();
	}
	OnSolved(false);
	return Result;
}

void APuzzleInteractable::ApplySolvedState()
{
	if (bHideWhenSolved)
	{
		SetActorHiddenInGame(true);
		SetActorEnableCollision(false);
	}
}

#undef LOCTEXT_NAMESPACE
