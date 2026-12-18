#include "UI/JamButtonWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Brushes/SlateNoResource.h"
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
	const FLinearColor DimColor(0.35f, 0.35f, 0.33f);
	const FLinearColor FocusColor(1.f, 0.62f, 0.1f);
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
			FocusedButton = Button;
		}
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
	Background->SetBrushColor(FLinearColor(0.f, 0.f, 0.f, 0.78f));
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
	Style.SetNormal(FSlateNoResource()).SetHovered(FSlateNoResource()).SetPressed(FSlateNoResource());
	Button->SetStyle(Style);
	Button->SetContent(MakeLabel(Text, 22, DimColor));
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
