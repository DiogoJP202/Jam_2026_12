#pragma once

#include "CoreMinimal.h"
#include "UI/JamButtonWidget.h"
#include "JamMenuWidget.generated.h"

/** Menu inicial e pausa. */
UCLASS()
class JAM_HUBBERS_API UJamMenuWidget : public UJamButtonWidget
{
	GENERATED_BODY()

public:
	virtual void ShowFor(EJamScreen Screen) override;

protected:
	virtual void NativeConstruct() override;
	virtual void BuildDefaultLayout() override;
	virtual TArray<UButton*> GetButtons() const override;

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
	UFUNCTION()
	void HandlePlay();
	UFUNCTION()
	void HandleResume();
	UFUNCTION()
	void HandleRestart();
	UFUNCTION()
	void HandleMainMenu();
	UFUNCTION()
	void HandleQuit();
};
