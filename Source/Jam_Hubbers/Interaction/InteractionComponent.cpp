#include "Interaction/InteractionComponent.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Interaction/JamInteractable.h"
#include "TimerManager.h"

UInteractionComponent::UInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UInteractionComponent::BeginPlay()
{
	Super::BeginPlay();
	GetWorld()->GetTimerManager().SetTimer(TraceTimer, this, &UInteractionComponent::UpdateFocus, TraceInterval, true);
}

bool UInteractionComponent::TryInteract()
{
	UpdateFocus();
	AActor* Target = FocusedActor.Get();
	if (!Target)
	{
		return false;
	}

	const FJamInteractionResult Result = IJamInteractable::Execute_Interact(Target);
	OnFeedback.Broadcast(Result);
	UpdateFocus();
	return true;
}

void UInteractionComponent::SetInteractionEnabled(bool bEnabled)
{
	bInteractionEnabled = bEnabled;
	UpdateFocus();
}

void UInteractionComponent::UpdateFocus()
{
	AActor* Target = bInteractionEnabled ? FindTarget() : nullptr;
	const FText Prompt = Target ? IJamInteractable::Execute_GetInteractionPrompt(Target) : FText::GetEmpty();

	if (FocusedActor.Get() != Target || !FocusedPrompt.EqualTo(Prompt))
	{
		FocusedActor = Target;
		FocusedPrompt = Prompt;
		OnFocusChanged.Broadcast(Target, Prompt);
	}
}

AActor* UInteractionComponent::FindTarget() const
{
	const APlayerController* Player = Cast<APlayerController>(GetOwner());
	if (!Player || !Player->GetPawn())
	{
		return nullptr;
	}

	FVector Start;
	FRotator Rotation;
	Player->GetPlayerViewPoint(Start, Rotation);

	// Canal Visibility: paredes e moveis bloqueiam a interacao com o que esta atras.
	FHitResult Hit;
	const FCollisionQueryParams Params(SCENE_QUERY_STAT(JamInteraction), false, Player->GetPawn());
	GetWorld()->LineTraceSingleByChannel(Hit, Start, Start + Rotation.Vector() * InteractionDistance, ECC_Visibility, Params);

	AActor* Target = Hit.GetActor();
	return Target && Target->Implements<UJamInteractable>() && IJamInteractable::Execute_IsInteractionEnabled(Target)
		? Target
		: nullptr;
}
