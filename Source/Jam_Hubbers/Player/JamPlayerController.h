#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "JamTypes.h"
#include "JamPlayerController.generated.h"

class UDocumentDefinition;
class UInputAction;
class UInputMappingContext;
class UInteractionComponent;
class ASafeInteractable;
class UJamButtonWidget;
class UUserWidget;
struct FInputActionValue;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FJamScreenChanged, EJamScreen, Screen);

/** Input, tela atual e criacao do HUD. Movimento e camera continuam no Character do template. */
UCLASS()
class JAM_HUBBERS_API AJamPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AJamPlayerController();
	void PlayFeedback(EJamSound Sound);

	UFUNCTION(BlueprintPure, Category = "Jam|UI")
	EJamScreen GetScreen() const { return Screen; }

	/** Documento aberto, nas telas Document e Journal. */
	UFUNCTION(BlueprintPure, Category = "Jam|UI")
	UDocumentDefinition* GetShownDocument() const { return ShownDocument; }

	UFUNCTION(BlueprintPure, Category = "Jam|Interacao")
	UInteractionComponent* GetInteraction() const { return Interaction; }

	UFUNCTION(BlueprintCallable, Category = "Jam|UI")
	void CloseScreen();

	/** Sai do menu inicial: texto de abertura e depois o jogo. */
	UFUNCTION(BlueprintCallable, Category = "Jam")
	void StartRun();

	/** Trechos do texto de abertura ja revelados. */
	UFUNCTION(BlueprintPure, Category = "Jam|UI")
	FText GetIntroText() const;

	/** Escolha feita na tela de viagem. */
	UFUNCTION(BlueprintCallable, Category = "Jam|Epocas")
	void TravelTo(EJamPeriod Period);

	/** Senha digitada no teclado. Certa, abre o cofre e fecha a tela. */
	UFUNCTION(BlueprintCallable, Category = "Jam|Cofre")
	bool SubmitCode(const FString& Entered);

	UFUNCTION(BlueprintPure, Category = "Jam|Cofre")
	int32 GetCodeLength() const;

	/** Nova partida, direto no jogo. */
	UFUNCTION(BlueprintCallable, Category = "Jam")
	void RestartRun();

	/** Nova partida, passando pelo menu inicial. */
	UFUNCTION(BlueprintCallable, Category = "Jam")
	void ReturnToMainMenu();

	/** Tela ou documento exibido mudou. */
	UPROPERTY(BlueprintAssignable, Category = "Jam|UI")
	FJamScreenChanged OnScreenChanged;

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void PlayerTick(float DeltaTime) override;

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

	UPROPERTY(EditDefaultsOnly, Category = "Jam|Input")
	TObjectPtr<UInputAction> PauseAction;

	/** Padrao: JamHUDWidget. Troque por um Widget Blueprint filho dele para refazer o visual. */
	UPROPERTY(EditDefaultsOnly, Category = "Jam|UI")
	TSubclassOf<UUserWidget> HUDClass;

	/** Padrao: JamMenuWidget. */
	UPROPERTY(EditDefaultsOnly, Category = "Jam|UI")
	TSubclassOf<UJamButtonWidget> MenuClass;

	/** Padrao: JamTravelWidget. */
	UPROPERTY(EditDefaultsOnly, Category = "Jam|UI")
	TSubclassOf<UJamButtonWidget> TravelClass;

	/** Padrao: JamKeypadWidget. */
	UPROPERTY(EditDefaultsOnly, Category = "Jam|UI")
	TSubclassOf<UJamButtonWidget> KeypadClass;

	/** Quanto a camera desce ao agachar. */
	UPROPERTY(EditDefaultsOnly, Category = "Jam|Camera", meta = (ClampMin = 0, Units = "cm"))
	float CrouchCameraDrop = 90.f;

	/** Leva a camera ao centro do corpo: no template ela fica atras, e o jogador parecia parar longe das coisas. */
	UPROPERTY(EditDefaultsOnly, Category = "Jam|Camera", meta = (Units = "cm"))
	float CameraForwardOffset = 13.5f;

	UPROPERTY(EditDefaultsOnly, Category = "Jam|Camera", meta = (ClampMin = 0))
	float CrouchCameraSpeed = 10.f;

	/** Espera entre abrir o cofre e mostrar a tela final. */
	UPROPERTY(EditDefaultsOnly, Category = "Jam|UI")
	float CompletionDelay = 1.5f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Jam|Interacao")
	TObjectPtr<UInteractionComponent> Interaction;

private:
	UPROPERTY(Transient)
	TObjectPtr<class UAudioComponent> ActiveAmbience;

	UFUNCTION()
	void StartAmbience(EJamPeriod Period);

	UFUNCTION()
	void StartTravelSound(EJamPeriod Period);

	void HandleIntroClick();
	void HandleInteract();
	void HandleCycle(const FInputActionValue& Value);
	void HandleJournal();
	void HandleCrouch();
	void HandlePause();

	UFUNCTION()
	void HandleFeedback(FJamInteractionResult Result);
	UFUNCTION()
	void HandleDocumentOpened(UDocumentDefinition* Document);
	UFUNCTION()
	void HandleFactAdded(FGameplayTag Fact);
	UFUNCTION()
	void HandlePeriodEvent(EJamPeriod Period);

	void ShowScreen(EJamScreen NewScreen, UDocumentDefinition* Document = nullptr);
	void UpdateInputLock();
	void OpenRun(const FString& Options);
	/** Revela o proximo trecho; depois do ultimo, so a tecla comeca o jogo. */
	void AdvanceIntro(bool bByPlayer);

	UPROPERTY()
	TArray<TObjectPtr<UJamButtonWidget>> ButtonScreens;

	TWeakObjectPtr<ASafeInteractable> KeypadTarget;
	int32 IntroLinesShown = 0;
	FTimerHandle IntroTimer;

	/** O que desce ao agachar: os bracos em primeira pessoa, com a camera presa neles. */
	UPROPERTY()
	TObjectPtr<USceneComponent> CameraMount;
	float CameraMountHeight = 0.f;

	UPROPERTY()
	TObjectPtr<UDocumentDefinition> ShownDocument;

	EJamScreen Screen = EJamScreen::Gameplay;
	FTimerHandle CompletionTimer;
};
