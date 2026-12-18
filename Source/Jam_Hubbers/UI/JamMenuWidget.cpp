#include "UI/JamMenuWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Brushes/SlateNoResource.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "JamSettings.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Layout/WidgetPath.h"
#include "Player/JamPlayerController.h"
#include "Styling/CoreStyle.h"

#define LOCTEXT_NAMESPACE "Jam"

namespace
{
	const FLinearColor TextColor(0.92f, 0.92f, 0.88f);
	const FLinearColor DimColor(0.35f, 0.35f, 0.33f);
	const FLinearColor FocusColor(1.f, 0.62f, 0.1f);

	UTextBlock* MakeLabel(UWidgetTree* Tree, const FText& Text, int32 Size, const FLinearColor& Color)
	{
		UTextBlock* Label = Tree->ConstructWidget<UTextBlock>();
		Label->SetText(Text);
		Label->SetFont(FCoreStyle::GetDefaultFontStyle("Mono", Size));
		Label->SetColorAndOpacity(FSlateColor(Color));
		Label->SetJustification(ETextJustify::Center);
		return Label;
	}

	UButton* MakeButton(UWidgetTree* Tree, UVerticalBox* Column, const FText& Text)
	{
		UButton* Button = Tree->ConstructWidget<UButton>();
		FButtonStyle Style = Button->GetStyle();
		Style.SetNormal(FSlateNoResource()).SetHovered(FSlateNoResource()).SetPressed(FSlateNoResource());
		Button->SetStyle(Style);
		Button->SetContent(MakeLabel(Tree, Text, 22, DimColor));
		Column->AddChildToVerticalBox(Button)->SetPadding(FMargin(0.f, 6.f));
		return Button;
	}
}

TSharedRef<SWidget> UJamMenuWidget::RebuildWidget()
{
	if (WidgetTree && !WidgetTree->RootWidget)
	{
		BuildDefaultLayout();
	}
	return Super::RebuildWidget();
}

void UJamMenuWidget::BuildDefaultLayout()
{
	UBorder* Background = WidgetTree->ConstructWidget<UBorder>();
	Background->SetBrushColor(FLinearColor(0.f, 0.f, 0.f, 0.78f));
	Background->SetHorizontalAlignment(HAlign_Center);
	Background->SetVerticalAlignment(VAlign_Center);
	WidgetTree->RootWidget = Background;

	UVerticalBox* Column = WidgetTree->ConstructWidget<UVerticalBox>();
	Background->SetContent(Column);

	TitleText = MakeLabel(WidgetTree, FText::GetEmpty(), 44, TextColor);
	Column->AddChildToVerticalBox(TitleText)->SetPadding(FMargin(0.f, 0.f, 0.f, 48.f));

	PlayButton = MakeButton(WidgetTree, Column, LOCTEXT("MenuPlay", "Começar"));
	ResumeButton = MakeButton(WidgetTree, Column, LOCTEXT("MenuResume", "Continuar"));
	RestartButton = MakeButton(WidgetTree, Column, LOCTEXT("MenuRestart", "Reiniciar"));
	MainMenuButton = MakeButton(WidgetTree, Column, LOCTEXT("MenuMain", "Menu principal"));
	QuitButton = MakeButton(WidgetTree, Column, LOCTEXT("MenuQuit", "Sair"));

	UTextBlock* Help = MakeLabel(WidgetTree, LOCTEXT("MenuHelp",
		"WASD andar    Mouse olhar    E interagir    Scroll trocar item\nTab diário    Ctrl agachar    Esc pausar"), 13, FLinearColor(0.55f, 0.55f, 0.52f));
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
		ResumeButton->OnClicked.AddUniqueDynamic(this, &UJamMenuWidget::HandlePlay);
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
	for (UButton* Button : GetButtons())
	{
		Button->OnHovered.AddUniqueDynamic(this, &UJamMenuWidget::HandleHovered);
	}
}

void UJamMenuWidget::ShowFor(EJamScreen Screen)
{
	const bool bMain = Screen == EJamScreen::MainMenu;
	const bool bPaused = Screen == EJamScreen::Paused;
	SetVisibility(bMain || bPaused ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);

	const auto Show = [](UWidget* Widget, bool bVisible)
	{
		if (Widget)
		{
			Widget->SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
		}
	};
	Show(PlayButton, bMain);
	Show(ResumeButton, bPaused);
	Show(RestartButton, bPaused);
	Show(MainMenuButton, bPaused);
	if (TitleText)
	{
		TitleText->SetText(bPaused ? LOCTEXT("PausedTitle", "Pausa") : GetDefault<UJamSettings>()->GameTitle);
	}
	FocusedButton = bMain ? PlayButton : bPaused ? ResumeButton : nullptr;
}

TSharedPtr<SWidget> UJamMenuWidget::GetInitialFocus() const
{
	return FocusedButton ? FocusedButton->GetCachedWidget() : nullptr;
}

TArray<UButton*> UJamMenuWidget::GetButtons() const
{
	TArray<UButton*> Buttons = { PlayButton, ResumeButton, RestartButton, MainMenuButton, QuitButton };
	Buttons.Remove(nullptr);
	return Buttons;
}

void UJamMenuWidget::NativeOnFocusChanging(const FWeakWidgetPath& PreviousFocusPath, const FWidgetPath& NewWidgetPath, const FFocusEvent& InFocusEvent)
{
	Super::NativeOnFocusChanging(PreviousFocusPath, NewWidgetPath, InFocusEvent);
	for (UButton* Button : GetButtons())
	{
		const TSharedPtr<SWidget> Widget = Button->GetCachedWidget();
		const bool bFocused = Widget && NewWidgetPath.ContainsWidget(Widget.Get());
		if (bFocused)
		{
			FocusedButton = Button;
		}
		if (UTextBlock* Label = Cast<UTextBlock>(Button->GetContent()))
		{
			Label->SetColorAndOpacity(FSlateColor(bFocused ? FocusColor : DimColor));
		}
	}
}

FReply UJamMenuWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	// Clique fora dos botoes: nao deixa o jogo capturar o mouse e devolve o foco ao menu.
	if (FocusedButton)
	{
		FocusedButton->SetKeyboardFocus();
	}
	return FReply::Handled();
}

void UJamMenuWidget::HandleHovered()
{
	for (UButton* Button : GetButtons())
	{
		if (Button->IsHovered())
		{
			Button->SetKeyboardFocus();
		}
	}
}

void UJamMenuWidget::HandlePlay()
{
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

AJamPlayerController* UJamMenuWidget::GetJamPlayer() const
{
	return CastChecked<AJamPlayerController>(GetOwningPlayer());
}

#undef LOCTEXT_NAMESPACE
