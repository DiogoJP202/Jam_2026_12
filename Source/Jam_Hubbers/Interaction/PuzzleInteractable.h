#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/JamInteractable.h"
#include "PuzzleInteractable.generated.h"

class UItemDefinition;
class UStaticMeshComponent;

/**
 * Objeto interativo configuravel: condicoes + item exigido -> fatos concedidos.
 * Sozinho ja serve como puzzle. Itens, documentos, portas e cofre herdam dele.
 * O estado resolvido e lido do progresso no BeginPlay, que roda de novo a cada troca de epoca.
 */
UCLASS()
class JAM_HUBBERS_API APuzzleInteractable : public AActor, public IJamInteractable
{
	GENERATED_BODY()

public:
	APuzzleInteractable();

	virtual bool IsInteractionEnabled_Implementation() const override;
	virtual FText GetInteractionPrompt_Implementation() const override;
	virtual FJamInteractionResult Interact_Implementation() override;

	UFUNCTION(BlueprintPure, Category = "Jam|Puzzle")
	bool IsSolved() const;

	/** Texto da mira, sem a tecla. Ex.: "Examinar painel" */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Interacao")
	FText Prompt;

	/** Pistas, puzzles anteriores e outros fatos necessarios. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Condicoes")
	FJamCondition Condition;

	/** Precisa estar selecionado no inventario. Vazio: nenhum item. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Condicoes")
	TObjectPtr<UItemDefinition> RequiredItem;

	/** Este e o ultimo uso do item: ele continua no inventario, marcado com X. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Condicoes")
	bool bLastItemUse = true;

	/** Fato que marca este objeto como resolvido. Deve ser unico. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Resultado")
	FGameplayTag SolvedFact;

	/** Outros fatos concedidos. Use Period.* para desbloquear uma epoca. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Resultado")
	FGameplayTagContainer GrantedFacts;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Resultado")
	FText SuccessMessage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Resultado")
	FText FailMessage;

	/** Pode ser usado de novo depois de resolvido (porta, documento). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Resultado")
	bool bRepeatable = false;

	/** Some do mapa ao ser resolvido (item coletado). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Resultado")
	bool bHideWhenSolved = false;

protected:
	virtual void BeginPlay() override;

	/** Fato efetivo de resolvido; itens e documentos usam a propria tag. */
	virtual FGameplayTag GetSolvedFact() const { return SolvedFact; }

	/** Acao da subclasse, com as condicoes ja satisfeitas. False: falhou ou pediu uma tela (OpenScreen); nada e gravado. */
	virtual bool Execute(FJamInteractionResult& Result)
	{
		Result.SuccessSound = EJamSound::Puzzle;
		return true;
	}

	/** Ajusta o visual para resolvido. */
	virtual void ApplySolvedState();

	/** Para som, luz e animacao no Blueprint. bRestored: ja estava resolvido ao voltar a esta epoca. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Jam|Puzzle")
	void OnSolved(bool bRestored);

	UFUNCTION(BlueprintImplementableEvent, Category = "Jam|Puzzle")
	void OnFailed();

	template <typename T>
	T* GetSystem() const { return GetGameInstance()->GetSubsystem<T>(); }

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Jam")
	TObjectPtr<UStaticMeshComponent> Mesh;

private:
	bool bSolvedLocally = false;
};
