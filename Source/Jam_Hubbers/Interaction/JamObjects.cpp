#include "Interaction/JamObjects.h"
#include "Components/StaticMeshComponent.h"
#include "Data/DocumentDefinition.h"
#include "Data/ItemDefinition.h"
#include "Engine/GameInstance.h"
#include "Systems/InventorySubsystem.h"
#include "Systems/JournalSubsystem.h"
#include "Systems/ProgressSubsystem.h"
#include "Systems/TimelineSubsystem.h"

#define LOCTEXT_NAMESPACE "Jam"

// --- Item

AItemPickup::AItemPickup()
{
	bHideWhenSolved = true;
}

void AItemPickup::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	if (Item && Item->Mesh)
	{
		Mesh->SetStaticMesh(Item->Mesh);
	}
}

FText AItemPickup::GetInteractionPrompt_Implementation() const
{
	return Prompt.IsEmpty() && Item
		? FText::Format(LOCTEXT("TakeItem", "Pegar {0}"), Item->DisplayName)
		: Super::GetInteractionPrompt_Implementation();
}

FGameplayTag AItemPickup::GetSolvedFact() const
{
	return Item ? Item->ItemTag : SolvedFact;
}

bool AItemPickup::Execute(FJamInteractionResult& Result)
{
	Result.SuccessSound = EJamSound::Pickup;
	return GetSystem<UInventorySubsystem>()->AddItem(Item);
}

// --- Documento

ADocumentPickup::ADocumentPickup()
{
	bRepeatable = true;
}

FText ADocumentPickup::GetInteractionPrompt_Implementation() const
{
	return Prompt.IsEmpty() && Document
		? FText::Format(LOCTEXT("ReadDocument", "Ler {0}"), Document->Title)
		: Super::GetInteractionPrompt_Implementation();
}

FGameplayTag ADocumentPickup::GetSolvedFact() const
{
	return Document ? Document->DocumentTag : SolvedFact;
}

bool ADocumentPickup::Execute(FJamInteractionResult& Result)
{
	GetSystem<UJournalSubsystem>()->OpenDocument(Document);
	return Document != nullptr;
}

// --- Porta temporal

ATimeDoor::ATimeDoor()
{
	bRepeatable = true;
	Prompt = LOCTEXT("DoorPrompt", "Atravessar");
	FailMessage = LOCTEXT("DoorLocked", "A porta não leva a lugar nenhum. Ainda.");
}

bool ATimeDoor::Execute(FJamInteractionResult& Result)
{
	UTimelineSubsystem* Timeline = GetSystem<UTimelineSubsystem>();
	if (!bPlayerChooses)
	{
		Result.SuccessSound = EJamSound::None;
		return Timeline->RequestTransition(TargetPeriod);
	}
	if (!Timeline->GetDestinations().IsEmpty())
	{
		Result.Message = FText::GetEmpty();
		Result.OpenScreen = EJamScreen::Travel;
	}
	return false;
}
// --- Cofre

ASafeInteractable::ASafeInteractable()
{
	SolvedFact = JamTags::Game_SafeOpened;
	Prompt = LOCTEXT("SafePrompt", "Abrir cofre");
	FailMessage = LOCTEXT("SafeLocked", "O cofre continua trancado.");

	Hinge = CreateDefaultSubobject<USceneComponent>(TEXT("Hinge"));
	Hinge->SetupAttachment(Mesh);
	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
	DoorMesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	DoorMesh->SetupAttachment(Hinge);
	Mesh->SetMobility(EComponentMobility::Movable);
}

bool ASafeInteractable::Execute(FJamInteractionResult& Result)
{
	if (!Code.IsEmpty() && !bCodeAccepted)
	{
		Result.Message = FText::GetEmpty();
		Result.OpenScreen = EJamScreen::Keypad;
		return false;
	}
	Result.SuccessSound = EJamSound::Safe;
	if (bCompletesGame)
	{
		GetSystem<UProgressSubsystem>()->AddFact(JamTags::Game_Completed);
	}
	return true;
}

FJamInteractionResult ASafeInteractable::SubmitCode(const FString& Entered)
{
	if (Entered != Code)
	{
		OnFailed();
		return FJamInteractionResult();
	}
	bCodeAccepted = true;
	const FJamInteractionResult Result = IJamInteractable::Execute_Interact(this);
	bCodeAccepted = false;
	return Result;
}

void ASafeInteractable::ApplySolvedState()
{
	Super::ApplySolvedState();
	Hinge->SetRelativeRotation(OpenRotation);
}

#undef LOCTEXT_NAMESPACE
