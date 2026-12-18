#pragma once

#include "Blueprint/UserWidget.h"
#include "CoreMinimal.h"
#include "JamMenuWidget.generated.h"

class AJamPlayerController;
class UButton;
class UTextBlock;
enum class EJamScreen : uint8;

/**
 * Menu inicial e pausa. Funciona com mouse ou com setas e Enter.
 * Como no HUD, um Widget Blueprint filho com os mesmos nomes de widget substitui o visual
 * (Menu Class no BP_JamPlayerController). Widgets ausentes sao ignorados.
 */
UCLASS()
class JAM_HUBBERS_API UJamMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Mostra os botoes da tela, ou esconde o menu se ela nao for MainMenu nem Paused. */
	void ShowFor(EJamScreen Screen);

	/** Botao que recebe o foco do teclado ao abrir. Nulo com o menu escondido. */
	TSharedPtr<SWidget> GetInitialFocus() const;

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeConstruct() override;
	virtual void NativeOnFocusChanging(const FWeakWidgetPath& PreviousFocusPath, const FWidgetPath& NewWidgetPath, const FFocusEvent& InFocusEvent) override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> TitleText;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UButton> PlayButton;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UButton> ResumeButton;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UButton> RestartButton;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UButton> MainMenuButton;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UButton> QuitButton;

private:
	void BuildDefaultLayout();
	TArray<UButton*> GetButtons() const;

	/** Serve para Comecar e Continuar: os dois levam ao jogo. */
	UFUNCTION()
	void HandlePlay();
	UFUNCTION()
	void HandleRestart();
	UFUNCTION()
	void HandleMainMenu();
	UFUNCTION()
	void HandleQuit();
	/** Passar o mouse move o foco, para haver um unico botao destacado. */
	UFUNCTION()
	void HandleHovered();

	AJamPlayerController* GetJamPlayer() const;

	UPROPERTY()
	TObjectPtr<UButton> FocusedButton;
};
