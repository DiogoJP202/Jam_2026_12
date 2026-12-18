#include "UI/JamButtonWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Framework/Application/SlateApplication.h"
#include "Layout/WidgetPath.h"
#include "Player/JamPlayerController.h"
#include "Styling/CoreStyle.h"

namespace
{
	const FLinearColor DimColor(0.66f, 0.83f, 0.84f);
	const FLinearColor FocusColor(0.005f, 0.025f, 0.04f);
}

TSharedRef<SWidget> UJamButtonWidget::RebuildWidget()
{
	if (WidgetTree && !WidgetTree->RootWidget)
	{
		BuildDefaultLayout();
	}
	return Super::RebuildWidget();
}

void UJamButtonWidget::NativeConstruct()
{
	Super::NativeConstruct();
	for (UButton* Button : GetButtons())
	{
		Button->OnHovered.AddUniqueDynamic(this, &UJamButtonWidget::HandleHovered);
	}
}

void UJamButtonWidget::Open(UButton* FirstButton)
{
	SetShown(this, FirstButton != nullptr);
	FocusedButton = FirstButton;
	CursorAtOpen = FSlateApplication::Get().GetCursorPos();
}

TSharedPtr<SWidget> UJamButtonWidget::GetInitialFocus() const
{
	return FocusedButton ? FocusedButton->GetCachedWidget() : nullptr;
}

void UJamButtonWidget::NativeOnFocusChanging(const FWeakWidgetPath& PreviousFocusPath, const FWidgetPath& NewWidgetPath, const FFocusEvent& InFocusEvent)
{
	Super::NativeOnFocusChanging(PreviousFocusPath, NewWidgetPath, InFocusEvent);
	for (UButton* Button : GetButtons())
	{
		const TSharedPtr<SWidget> Widget = Button->GetCachedWidget();
		const bool bFocused = Widget && NewWidgetPath.ContainsWidget(Widget.Get());
		if (bFocused)
		{
			if (FocusedButton && FocusedButton != Button)
			{
				GetJamPlayer()->PlayFeedback(EJamSound::Focus);
			}
			FocusedButton = Button;
		}
		Button->SetBackgroundColor(bFocused ? FLinearColor(0.17f, 0.95f, 0.82f) : FLinearColor(0.018f, 0.057f, 0.083f));
		if (UTextBlock* Label = Cast<UTextBlock>(Button->GetContent()))
		{
			Label->SetColorAndOpacity(FSlateColor(bFocused ? FocusColor : DimColor));
		}
	}
}

FReply UJamButtonWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	// Clique fora dos botoes: nao deixa o jogo capturar o mouse e devolve o foco a tela.
	if (FocusedButton)
	{
		FocusedButton->SetKeyboardFocus();
	}
	return FReply::Handled();
}

void UJamButtonWidget::HandleHovered()
{
	// A tela pode abrir embaixo de um cursor parado: sem isto, o Enter acionaria um botao que ninguem escolheu.
	if (FSlateApplication::Get().GetCursorPos().Equals(CursorAtOpen, 1.0))
	{
		return;
	}
	for (UButton* Button : GetButtons())
	{
		if (Button->IsHovered())
		{
			Button->SetKeyboardFocus();
		}
	}
}

UVerticalBox* UJamButtonWidget::MakeColumn()
{
	UBorder* Background = WidgetTree->ConstructWidget<UBorder>();
	Background->SetBrushColor(FLinearColor(0.002f, 0.009f, 0.022f, 0.82f));
	Background->SetHorizontalAlignment(HAlign_Center);
	Background->SetVerticalAlignment(VAlign_Center);
	WidgetTree->RootWidget = Background;

	UVerticalBox* Column = WidgetTree->ConstructWidget<UVerticalBox>();
	Background->SetContent(Column);
	return Column;
}

UTextBlock* UJamButtonWidget::MakeLabel(const FText& Text, int32 Size, const FLinearColor& Color)
{
	UTextBlock* Label = WidgetTree->ConstructWidget<UTextBlock>();
	Label->SetText(Text);
	Label->SetFont(FCoreStyle::GetDefaultFontStyle("Mono", Size));
	Label->SetColorAndOpacity(FSlateColor(Color));
	Label->SetJustification(ETextJustify::Center);
	return Label;
}

UButton* UJamButtonWidget::MakeButton(FName Name, const FText& Text)
{
	UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), Name);
	FButtonStyle Style = Button->GetStyle();
	const FSlateRoundedBoxBrush Frame(FLinearColor::White, 2.f, FLinearColor(0.27f, 0.64f, 0.67f, 0.6f), 1.f);
	Style.SetNormal(Frame).SetHovered(Frame).SetPressed(Frame);
	Style.SetNormalPadding(FMargin(22.f, 9.f)).SetPressedPadding(FMargin(22.f, 11.f, 22.f, 7.f));
	Button->SetBackgroundColor(FLinearColor(0.018f, 0.057f, 0.083f));
	Button->SetStyle(Style);
	Button->SetContent(MakeLabel(Text, 20, DimColor));
	return Button;
}

void UJamButtonWidget::SetShown(UWidget* Widget, bool bShown)
{
	if (Widget)
	{
		Widget->SetVisibility(bShown ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}

AJamPlayerController* UJamButtonWidget::GetJamPlayer() const
{
	return CastChecked<AJamPlayerController>(GetOwningPlayer());
}
