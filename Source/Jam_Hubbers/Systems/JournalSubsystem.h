#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "JournalSubsystem.generated.h"

class UDocumentDefinition;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FJamDocumentOpened, UDocumentDefinition*, Document);

/** Documentos encontrados e pedidos de leitura. */
UCLASS()
class JAM_HUBBERS_API UJournalSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Registra (se for novo) e pede a exibicao do documento. */
	UFUNCTION(BlueprintCallable, Category = "Jam|Diario")
	void OpenDocument(UDocumentDefinition* Document);

	UFUNCTION(BlueprintPure, Category = "Jam|Diario")
	bool HasDocument(const UDocumentDefinition* Document) const { return Documents.Contains(Document); }

	/** Ordenados por SortOrder. */
	UFUNCTION(BlueprintPure, Category = "Jam|Diario")
	TArray<UDocumentDefinition*> GetDocuments() const;

	UPROPERTY(BlueprintAssignable, Category = "Jam|Diario")
	FJamDocumentOpened OnDocumentOpened;

private:
	UFUNCTION()
	void HandleRunReset();

	UPROPERTY()
	TArray<TObjectPtr<UDocumentDefinition>> Documents;
};
