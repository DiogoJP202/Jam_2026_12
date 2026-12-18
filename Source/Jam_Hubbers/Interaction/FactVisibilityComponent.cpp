#include "Interaction/FactVisibilityComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Systems/ProgressSubsystem.h"

void UFactVisibilityComponent::BeginPlay()
{
	Super::BeginPlay();
	GetWorld()->GetGameInstance()->GetSubsystem<UProgressSubsystem>()->OnFactAdded.AddUniqueDynamic(this, &UFactVisibilityComponent::HandleFactAdded);
	Refresh();
}

void UFactVisibilityComponent::EndPlay(const EEndPlayReason::Type Reason)
{
	if (const UGameInstance* Game = GetWorld()->GetGameInstance())
	{
		if (UProgressSubsystem* Progress = Game->GetSubsystem<UProgressSubsystem>())
		{
			Progress->OnFactAdded.RemoveAll(this);
		}
	}
	Super::EndPlay(Reason);
}

void UFactVisibilityComponent::HandleFactAdded(FGameplayTag Fact)
{
	Refresh();
}

void UFactVisibilityComponent::Refresh()
{
	AActor* Owner = GetOwner();
	const bool bVisible = GetWorld()->GetGameInstance()->GetSubsystem<UProgressSubsystem>()->MeetsCondition(VisibleWhen);
	if (bVisible ? bHiddenHere : !Owner->IsHidden())
	{
		bHiddenHere = !bVisible;
		Owner->SetActorHiddenInGame(!bVisible);
		Owner->SetActorEnableCollision(bVisible);
	}
}
