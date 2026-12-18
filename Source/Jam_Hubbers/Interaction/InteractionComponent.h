#pragma once

#include "Components/ActorComponent.h"
#include "CoreMinimal.h"
#include "JamTypes.h"
#include "InteractionComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FJamFocusChanged, AActor*, Target, FText, Prompt);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FJamInteractionFeedback, FJamInteractionResult, Result);

/** Fica no PlayerController. Procura objetos interativos na mira e executa a interacao. */
UCLASS(ClassGroup = "Jam", meta = (BlueprintSpawnableComponent))
class JAM_HUBBERS_API UInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInteractionComponent();

	virtual void BeginPlay() override;

	/** Usa o objeto na mira. Retorna false se nao houver nenhum. */
	UFUNCTION(BlueprintCallable, Category = "Jam|Interacao")
	bool TryInteract();

	/** Desligado, solta o foco e para de procurar (leitura, transicao). */
	UFUNCTION(BlueprintCallable, Category = "Jam|Interacao")
	void SetInteractionEnabled(bool bEnabled);

	UFUNCTION(BlueprintPure, Category = "Jam|Interacao")
	AActor* GetFocusedActor() const { return FocusedActor.Get(); }

	/** Medida a partir dos olhos, que ficam a cerca de 165 cm do chao. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jam|Interacao", meta = (ClampMin = 0, Units = "cm"))
	float InteractionDistance = 150.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jam|Interacao", meta = (ClampMin = 0.01, Units = "s"))
	float TraceInterval = 0.05f;

	/** Objeto na mira ou texto do prompt mudou. Target nulo: nada na mira. */
	UPROPERTY(BlueprintAssignable, Category = "Jam|Interacao")
	FJamFocusChanged OnFocusChanged;

	UPROPERTY(BlueprintAssignable, Category = "Jam|Interacao")
	FJamInteractionFeedback OnFeedback;

private:
	void UpdateFocus();
	AActor* FindTarget() const;

	TWeakObjectPtr<AActor> FocusedActor;
	FText FocusedPrompt;
	bool bInteractionEnabled = true;
	FTimerHandle TraceTimer;
};
