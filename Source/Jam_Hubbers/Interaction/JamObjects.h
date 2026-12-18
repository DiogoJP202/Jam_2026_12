#pragma once

#include "CoreMinimal.h"
#include "Interaction/PuzzleInteractable.h"
#include "JamObjects.generated.h"

class UDocumentDefinition;

/** Item coletavel. Basta definir Item. */
UCLASS()
class JAM_HUBBERS_API AItemPickup : public APuzzleInteractable
{
	GENERATED_BODY()

public:
	AItemPickup();
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual FText GetInteractionPrompt_Implementation() const override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Item")
	TObjectPtr<UItemDefinition> Item;

protected:
	virtual FGameplayTag GetSolvedFact() const override;
	virtual bool Execute(FJamInteractionResult& Result) override;
};

/** Documento legivel. Continua no mapa para ser relido, salvo se Hide When Solved estiver ligado. */
UCLASS()
class JAM_HUBBERS_API ADocumentPickup : public APuzzleInteractable
{
	GENERATED_BODY()

public:
	ADocumentPickup();
	virtual FText GetInteractionPrompt_Implementation() const override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Documento")
	TObjectPtr<UDocumentDefinition> Document;

protected:
	virtual FGameplayTag GetSolvedFact() const override;
	virtual bool Execute(FJamInteractionResult& Result) override;
};

/** O jogador escolhe entre as epocas que ja conhece, ou a porta leva a uma epoca fixa. */
UCLASS()
class JAM_HUBBERS_API ATimeDoor : public APuzzleInteractable
{
	GENERATED_BODY()

public:
	ATimeDoor();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Epocas")
	bool bPlayerChooses = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Epocas", meta = (EditCondition = "!bPlayerChooses"))
	EJamPeriod TargetPeriod = EJamPeriod::Devastation;

protected:
	virtual bool Execute(FJamInteractionResult& Result) override;
};

/** Cofre: cumpridas as condicoes, pede a senha; aberto, conclui o jogo. */
UCLASS()
class JAM_HUBBERS_API ASafeInteractable : public APuzzleInteractable
{
	GENERATED_BODY()

public:
	ASafeInteractable();

	/** So digitos. Vazia: abre sem teclado. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Cofre")
	FString Code;

	/** Confere a senha e, se estiver certa, abre. */
	UFUNCTION(BlueprintCallable, Category = "Jam|Cofre")
	FJamInteractionResult SubmitCode(const FString& Entered);

	/** Desligue se o desfecho for disparado por outra coisa. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Cofre")
	bool bCompletesGame = true;

	/** Rotacao da tampa quando aberta. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Cofre")
	FRotator OpenRotation = FRotator(0.f, 110.f, 0.f);

protected:
	virtual bool Execute(FJamInteractionResult& Result) override;
	virtual void ApplySolvedState() override;

	/** Eixo da dobradica: a tampa gira em torno dele. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Jam")
	TObjectPtr<USceneComponent> Hinge;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Jam")
	TObjectPtr<UStaticMeshComponent> DoorMesh;

private:
	bool bCodeAccepted = false;
};
