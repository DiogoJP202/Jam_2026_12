#include "UI/JamMenuWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "JamSettings.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/JamPlayerController.h"

#define LOCTEXT_NAMESPACE "Jam"

void UJamMenuWidget::BuildDefaultLayout()
{
	UVerticalBox* Column = MakeColumn();
	TitleText = MakeLabel(FText::GetEmpty(), 52, FLinearColor(0.52f, 1.f, 0.91f));
	Column->AddChildToVerticalBox(TitleText)->SetPadding(FMargin(0.f, 0.f, 0.f, 48.f));

	PlayButton = MakeButton("PlayButton", LOCTEXT("MenuPlay", "Começar"));
	ResumeButton = MakeButton("ResumeButton", LOCTEXT("MenuResume", "Continuar"));
	RestartButton = MakeButton("RestartButton", LOCTEXT("MenuRestart", "Reiniciar"));
	MainMenuButton = MakeButton("MainMenuButton", LOCTEXT("MenuMain", "Menu principal"));
	QuitButton = MakeButton("QuitButton", LOCTEXT("MenuQuit", "Sair"));
	for (UButton* Button : GetButtons())
	{
		Column->AddChildToVerticalBox(Button)->SetPadding(FMargin(0.f, 4.f));
	}

	UTextBlock* Help = MakeLabel(LOCTEXT("MenuHelp",
		"WASD andar    Mouse olhar    E interagir    Scroll trocar item\nTab diário    Ctrl agachar    Esc pausar"), 15, FLinearColor(0.72f, 0.83f, 0.88f));
	Column->AddChildToVerticalBox(Help)->SetPadding(FMargin(0.f, 56.f, 0.f, 0.f));
}

void UJamMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if (PlayButton)
	{
		PlayButton->OnClicked.AddUniqueDynamic(this, &UJamMenuWidget::HandlePlay);
	}
	if (ResumeButton)
	{
		ResumeButton->OnClicked.AddUniqueDynamic(this, &UJamMenuWidget::HandleResume);
	}
	if (RestartButton)
	{
		RestartButton->OnClicked.AddUniqueDynamic(this, &UJamMenuWidget::HandleRestart);
	}
	if (MainMenuButton)
	{
		MainMenuButton->OnClicked.AddUniqueDynamic(this, &UJamMenuWidget::HandleMainMenu);
	}
	if (QuitButton)
	{
		QuitButton->OnClicked.AddUniqueDynamic(this, &UJamMenuWidget::HandleQuit);
	}
}

void UJamMenuWidget::ShowFor(EJamScreen Screen)
{
	const bool bMain = Screen == EJamScreen::MainMenu;
	const bool bPaused = Screen == EJamScreen::Paused;
	SetShown(PlayButton, bMain);
	SetShown(ResumeButton, bPaused);
	SetShown(RestartButton, bPaused);
	SetShown(MainMenuButton, bPaused);
	if (TitleText)
	{
		TitleText->SetText(bPaused ? LOCTEXT("PausedTitle", "Pausa") : GetDefault<UJamSettings>()->GameTitle);
	}
	Open(bMain ? PlayButton : bPaused ? ResumeButton : nullptr);
}

TArray<UButton*> UJamMenuWidget::GetButtons() const
{
	TArray<UButton*> Buttons = { PlayButton, ResumeButton, RestartButton, MainMenuButton, QuitButton };
	Buttons.Remove(nullptr);
	return Buttons;
}

void UJamMenuWidget::HandlePlay()
{
	GetJamPlayer()->PlayFeedback(EJamSound::Confirm);
	GetJamPlayer()->StartRun();
}

void UJamMenuWidget::HandleResume()
{
	GetJamPlayer()->PlayFeedback(EJamSound::Confirm);
	GetJamPlayer()->CloseScreen();
}

void UJamMenuWidget::HandleRestart()
{
	GetJamPlayer()->RestartRun();
}

void UJamMenuWidget::HandleMainMenu()
{
	GetJamPlayer()->ReturnToMainMenu();
}

void UJamMenuWidget::HandleQuit()
{
	UKismetSystemLibrary::QuitGame(this, GetJamPlayer(), EQuitPreference::Quit, false);
}

#undef LOCTEXT_NAMESPACE
