#include "Systems/ProgressSubsystem.h"
#include "Jam_Hubbers.h"

bool UProgressSubsystem::AddFact(FGameplayTag Fact)
{
	if (!Fact.IsValid() || Facts.HasTagExact(Fact))
	{
		return false;
	}
	Facts.AddTag(Fact);
	UE_LOG(LogJam, Log, TEXT("Fato: %s"), *Fact.ToString());
	OnFactAdded.Broadcast(Fact);
	return true;
}

void UProgressSubsystem::AddFacts(const FGameplayTagContainer& NewFacts)
{
	for (const FGameplayTag& Fact : NewFacts)
	{
		AddFact(Fact);
	}
}

bool UProgressSubsystem::MeetsCondition(const FJamCondition& Condition) const
{
	return Facts.HasAllExact(Condition.RequiredFacts) && !Facts.HasAnyExact(Condition.BlockedFacts);
}

void UProgressSubsystem::ResetRun()
{
	Facts.Reset();
	UE_LOG(LogJam, Log, TEXT("Partida reiniciada"));
	OnRunReset.Broadcast();
}
