#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "JamTypes.h"
#include "DocumentDefinition.generated.h"

/** Documento narrativo. Um Data Asset por documento. */
UCLASS(BlueprintType)
class JAM_HUBBERS_API UDocumentDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Identificador unico e tambem o fato "ja foi lido". Ex.: Doc.Nota.Hospede */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Documento", meta = (Categories = "Doc"))
	FGameplayTag DocumentTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Documento")
	FText Title;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Documento", meta = (MultiLine = true))
	FText Body;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Documento")
	EJamPeriod Period = EJamPeriod::Cyberpunk;

	/** Posicao no diario (menor primeiro). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Documento")
	int32 SortOrder = 0;
};
