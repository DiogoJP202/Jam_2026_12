#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "JamTypes.h"
#include "JamPlayerController.generated.h"

class UDocumentDefinition;
class UInputAction;
class UInputMappingContext;
class UInteractionComponent;
class UUserWidget;
struct FInputActionValue;

/** O que esta na tela. Define tambem o que as teclas fazem. */
UENUM(BlueprintType)
enum class EJamScreen : uint8
{
	Gameplay,
	Document,
	Journal,
	Completed
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FJamScreenChanged, EJamScreen, Screen);

/** Input, tela atual e criacao do HUD. Movimento e camera continuam no Character do template. */
UCLASS()
class JAM_HUBBERS_API AJamPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AJamPlayerController();

	UFUNCTION(BlueprintPure, Category = "Jam|UI")
	EJamScreen GetScreen() const { return Screen; }

	/** Documento aberto, nas telas Document e Journal. */
	UFUNCTION(BlueprintPure, Category = "Jam|UI")
	UDocumentDefinition* GetShownDocument() const { return ShownDocument; }

	UFUNCTION(BlueprintPure, Category = "Jam|Interacao")
	UInteractionComponent* GetInteraction() const { return Interaction; }

	UFUNCTION(BlueprintCallable, Category = "Jam|UI")
	void CloseScreen();

	UFUNCTION(BlueprintCallable, Category = "Jam")
	void RestartRun();

	/** Tela ou documento exibido mudou. */
	UPROPERTY(BlueprintAssignable, Category = "Jam|UI")
	FJamScreenChanged OnScreenChanged;

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn* InPawn) override;

	UPROPERTY(EditDefaultsOnly, Category = "Jam|Input")
	TArray<TObjectPtr<UInputMappingContext>> MappingContexts;

	UPROPERTY(EditDefaultsOnly, Category = "Jam|Input")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditDefaultsOnly, Category = "Jam|Input")
	TObjectPtr<UInputAction> CycleAction;

	UPROPERTY(EditDefaultsOnly, Category = "Jam|Input")
	TObjectPtr<UInputAction> JournalAction;

	UPROPERTY(EditDefaultsOnly, Category = "Jam|Input")
	TObjectPtr<UInputAction> CrouchAction;

	/** Padrao: JamHUDWidget. Troque por um Widget Blueprint filho dele para refazer o visual. */
	UPROPERTY(EditDefaultsOnly, Category = "Jam|UI")
	TSubclassOf<UUserWidget> HUDClass;

	/** Espera entre abrir o cofre e mostrar a tela final. */
	UPROPERTY(EditDefaultsOnly, Category = "Jam|UI")
	float CompletionDelay = 1.5f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Jam|Interacao")
	TObjectPtr<UInteractionComponent> Interaction;

private:
	void HandleInteract();
	void HandleCycle(const FInputActionValue& Value);
	void HandleJournal();
	void HandleCrouch();

	UFUNCTION()
	void HandleDocumentOpened(UDocumentDefinition* Document);
	UFUNCTION()
	void HandleFactAdded(FGameplayTag Fact);
	UFUNCTION()
	void HandlePeriodEvent(EJamPeriod Period);

	void ShowScreen(EJamScreen NewScreen, UDocumentDefinition* Document = nullptr);
	void UpdateInputLock();

	UPROPERTY()
	TObjectPtr<UDocumentDefinition> ShownDocument;

	EJamScreen Screen = EJamScreen::Gameplay;
	FTimerHandle CompletionTimer;
};
