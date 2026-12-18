#pragma once

#include "Blueprint/UserWidget.h"
#include "CoreMinimal.h"
#include "JamTypes.h"
#include "JamHUDWidget.generated.h"

class AJamPlayerController;
class UImage;
class UTextBlock;
class UWidget;

/**
 * HUD provisorio, montado em codigo. So le estado e escuta eventos.
 * Para refazer o visual: crie um Widget Blueprint filho desta classe, use os mesmos nomes de
 * widget abaixo e aponte HUD Class no BP_JamPlayerController. Widgets ausentes sao ignorados.
 */
UCLASS()
class JAM_HUBBERS_API UJamHUDWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UWidget> Crosshair;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> PromptText;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> MessageText;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> ItemText;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UImage> ItemIcon;
	/** O X de item sem mais utilidade. */
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UWidget> ItemUsedMark;

	/** Painel unico para abertura, leitura, diario e tela final. */
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UWidget> Panel;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> PanelTitle;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> PanelBody;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> PanelHint;

	UPROPERTY(EditDefaultsOnly, Category = "Jam")
	float MessageSeconds = 3.f;

private:
	void BuildDefaultLayout();

	UFUNCTION()
	void HandleFocusChanged(AActor* Target, FText Prompt);
	UFUNCTION()
	void HandleFeedback(FJamInteractionResult Result);
	UFUNCTION()
	void HandleInventoryChanged();
	UFUNCTION()
	void HandleScreenChanged(EJamScreen Screen);

	AJamPlayerController* GetJamPlayer() const;

	FTimerHandle MessageTimer;
};
