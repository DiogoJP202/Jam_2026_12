#pragma once

#include "Blueprint/UserWidget.h"
#include "CoreMinimal.h"
#include "JamTypes.h"
#include "JamButtonWidget.generated.h"

class AJamPlayerController;
class UButton;
class UTextBlock;
class UVerticalBox;

/**
 * Base das telas com botoes (menu, viagem, teclado). Funciona com mouse ou com setas e Enter.
 * Um Widget Blueprint filho com os mesmos nomes de widget substitui o visual montado em codigo.
 */
UCLASS(Abstract)
class JAM_HUBBERS_API UJamButtonWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Abre se a tela for a deste widget; senao, esconde. */
	virtual void ShowFor(EJamScreen Screen) {}

	/** Botao que recebe o foco do teclado. Nulo com a tela escondida. */
	TSharedPtr<SWidget> GetInitialFocus() const;

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeConstruct() override;
	virtual void NativeOnFocusChanging(const FWeakWidgetPath& PreviousFocusPath, const FWidgetPath& NewWidgetPath, const FFocusEvent& InFocusEvent) override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual void BuildDefaultLayout() {}
	virtual TArray<UButton*> GetButtons() const { return {}; }

	/** Mostra a tela com o foco neste botao. Nulo: esconde. */
	void Open(UButton* FirstButton);

	/** Fundo escuro com uma coluna centralizada. */
	UVerticalBox* MakeColumn();
	UTextBlock* MakeLabel(const FText& Text, int32 Size, const FLinearColor& Color);
	UButton* MakeButton(FName Name, const FText& Text);

	static void SetShown(UWidget* Widget, bool bShown);

	AJamPlayerController* GetJamPlayer() const;

	/** Botao destacado. Durante um clique, e o botao clicado. */
	UPROPERTY()
	TObjectPtr<UButton> FocusedButton;

private:
	/** Passar o mouse move o foco, para haver um unico botao destacado. */
	UFUNCTION()
	void HandleHovered();

	FVector2D CursorAtOpen = FVector2D::ZeroVector;
};
