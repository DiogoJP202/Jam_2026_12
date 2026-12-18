#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "ItemDefinition.generated.h"

class UStaticMesh;
class UTexture2D;

/** Item utilizavel. Um Data Asset por item. */
UCLASS(BlueprintType)
class JAM_HUBBERS_API UItemDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Identificador unico e tambem o fato "ja foi coletado". Ex.: Item.Chave.Cofre */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item", meta = (Categories = "Item"))
	FGameplayTag ItemTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item", meta = (MultiLine = true))
	FText Description;

	/** Opcional: sem icone, a UI mostra so o nome. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	TObjectPtr<UTexture2D> Icon;

	/** Opcional: aplicada automaticamente ao ItemPickup no mapa. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	TObjectPtr<UStaticMesh> Mesh;
};
