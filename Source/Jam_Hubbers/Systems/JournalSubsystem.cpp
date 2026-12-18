#include "Systems/JournalSubsystem.h"
#include "Data/DocumentDefinition.h"
#include "Systems/ProgressSubsystem.h"

void UJournalSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	UProgressSubsystem* Progress = Collection.InitializeDependency<UProgressSubsystem>();
	Progress->OnRunReset.AddDynamic(this, &UJournalSubsystem::HandleRunReset);
}

void UJournalSubsystem::OpenDocument(UDocumentDefinition* Document)
{
	if (!Document)
	{
		return;
	}
	if (!Documents.Contains(Document))
	{
		Documents.Add(Document);
		Documents.StableSort([](const UDocumentDefinition& A, const UDocumentDefinition& B)
		{
			return A.SortOrder < B.SortOrder;
		});
	}
	OnDocumentOpened.Broadcast(Document);
}

TArray<UDocumentDefinition*> UJournalSubsystem::GetDocuments() const
{
	return ObjectPtrDecay(Documents);
}

void UJournalSubsystem::HandleRunReset()
{
	Documents.Reset();
}
