#pragma once

#include "CoreMinimal.h"
#include "UI/JamButtonWidget.h"
#include "JamChoiceWidgets.generated.h"

/** Escolha da epoca ao usar a porta. So lista as epocas ja conhecidas, menos a atual. */
UCLASS()
class JAM_HUBBERS_API UJamTravelWidget : public UJamButtonWidget
{
	GENERATED_BODY()

public:
	virtual void ShowFor(EJamScreen Screen) override;

protected:
	virtual void NativeConstruct() override;
	virtual void BuildDefaultLayout() override;
	virtual TArray<UButton*> GetButtons() const override;

	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UButton> CyberpunkButton;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UButton> DevastationButton;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UButton> RecoveryButton;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UButton> StayButton;

private:
	/** Na ordem de EJamPeriod. */
	TArray<UButton*> GetPeriodButtons() const { return { CyberpunkButton, DevastationButton, RecoveryButton }; }

	UFUNCTION()
	void HandlePeriod();
	UFUNCTION()
	void HandleStay();
};

/**
 * Teclado numerico do cofre. Aceita mouse, setas e Enter, ou os numeros do teclado.
 * Confere sozinho ao completar a quantidade de digitos da senha.
 * Num Widget Blueprint filho, os botoes se chamam Digit0 a Digit9.
 */
UCLASS()
class JAM_HUBBERS_API UJamKeypadWidget : public UJamButtonWidget
{
	GENERATED_BODY()

public:
	virtual void ShowFor(EJamScreen Screen) override;

protected:
	virtual void NativeConstruct() override;
	virtual void BuildDefaultLayout() override;
	virtual TArray<UButton*> GetButtons() const override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> DisplayText;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> MessageText;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UButton> EraseButton;
	UPROPERTY(BlueprintReadOnly, Category = "Jam", meta = (BindWidgetOptional))
	TObjectPtr<UButton> LeaveButton;

private:
	UButton* FindDigit(int32 Digit) const;
	void AddDigit(int32 Digit);
	void Refresh(const FText& Message);

	UFUNCTION()
	void HandleDigit();
	UFUNCTION()
	void HandleErase();
	UFUNCTION()
	void HandleLeave();

	FString Entered;
};
