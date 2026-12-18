#include "UI/JamHUDWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Image.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Data/DocumentDefinition.h"
#include "Data/ItemDefinition.h"
#include "Engine/GameInstance.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "Interaction/InteractionComponent.h"
#include "Player/JamPlayerController.h"
#include "Styling/CoreStyle.h"
#include "Systems/InventorySubsystem.h"
#include "Systems/JournalSubsystem.h"
#include "TimerManager.h"

#define LOCTEXT_NAMESPACE "Jam"

namespace
{
	void SetVisible(UWidget* Widget, bool bVisible)
	{
		if (Widget)
		{
			Widget->SetVisibility(bVisible ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
		}
	}

	void SetTextOrHide(UTextBlock* Block, const FText& Text)
	{
		if (Block)
		{
			Block->SetText(Text);
			SetVisible(Block, !Text.IsEmpty());
			if (UBorder* Plate = Cast<UBorder>(Block->GetParent()))
			{
				SetVisible(Plate, !Text.IsEmpty());
			}
		}
	}

	UTextBlock* MakeText(UWidgetTree* Tree, int32 Size, const FLinearColor& Color)
	{
		UTextBlock* Block = Tree->ConstructWidget<UTextBlock>();
		Block->SetFont(FCoreStyle::GetDefaultFontStyle("Mono", Size));
		Block->SetColorAndOpacity(FSlateColor(Color));
		Block->SetShadowOffset(FVector2D(1.5, 1.5));
		Block->SetShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.8f));
		Block->SetJustification(ETextJustify::Center);
		return Block;
	}

	/** Posiciona pelo proprio centro, em fracao da tela. */
	void Place(UCanvasPanel* Canvas, UWidget* Widget, const FVector2D& Anchor, const FVector2D& Alignment, const FVector2D& Offset)
	{
		UCanvasPanelSlot* CanvasSlot = Canvas->AddChildToCanvas(Widget);
		CanvasSlot->SetAnchors(FAnchors(Anchor.X, Anchor.Y));
		CanvasSlot->SetAlignment(Alignment);
		CanvasSlot->SetPosition(Offset);
		CanvasSlot->SetAutoSize(true);
	}
}

TSharedRef<SWidget> UJamHUDWidget::RebuildWidget()
{
	if (WidgetTree && !WidgetTree->RootWidget)
	{
		BuildDefaultLayout();
	}
	return Super::RebuildWidget();
}

void UJamHUDWidget::BuildDefaultLayout()
{
	const FLinearColor White(0.92f, 0.92f, 0.88f);
	const FLinearColor Dim(0.57f, 0.84f, 0.9f);
	const FLinearColor Accent(0.25f, 1.f, 0.84f);
	const FVector2D Center(0.5, 0.5);

	UCanvasPanel* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>();
	WidgetTree->RootWidget = Canvas;

	UTextBlock* Dot = MakeText(WidgetTree, 16, White);
	Dot->SetText(INVTEXT("+"));
	Crosshair = Dot;
	Place(Canvas, Crosshair, Center, Center, FVector2D::ZeroVector);

	auto BackedText = [this](UTextBlock* Text)
	{
		UBorder* Plate = WidgetTree->ConstructWidget<UBorder>();
		Plate->SetBrushColor(FLinearColor(0.002f, 0.01f, 0.02f, 0.9f));
		Plate->SetPadding(FMargin(14.f, 6.f));
		Plate->SetContent(Text);
		return Plate;
	};

	PromptText = MakeText(WidgetTree, 20, Accent);
	Place(Canvas, BackedText(PromptText), FVector2D(0.5, 0.58), Center, FVector2D::ZeroVector);

	MessageText = MakeText(WidgetTree, 19, FLinearColor(1.f, 0.81f, 0.44f));
	Place(Canvas, BackedText(MessageText), FVector2D(0.5, 0.82), Center, FVector2D::ZeroVector);

	ItemText = MakeText(WidgetTree, 19, Accent);
	UTextBlock* UsedMark = MakeText(WidgetTree, 24, FLinearColor(1.f, 0.24f, 0.12f));
	UsedMark->SetText(INVTEXT("X"));
	ItemUsedMark = UsedMark;
	UHorizontalBox* ItemRow = WidgetTree->ConstructWidget<UHorizontalBox>();
	UHorizontalBoxSlot* MarkSlot = ItemRow->AddChildToHorizontalBox(ItemUsedMark);
	MarkSlot->SetPadding(FMargin(0.f, 0.f, 12.f, 0.f));
	MarkSlot->SetVerticalAlignment(VAlign_Center);
	ItemRow->AddChildToHorizontalBox(ItemText)->SetVerticalAlignment(VAlign_Center);
	Place(Canvas, ItemRow, FVector2D(1.0, 1.0), FVector2D(1.0, 1.0), FVector2D(-40, -36));
	ItemIcon = WidgetTree->ConstructWidget<UImage>();
	Place(Canvas, ItemIcon, FVector2D(1.0, 1.0), FVector2D(1.0, 1.0), FVector2D(-40, -76));

	UBorder* Background = WidgetTree->ConstructWidget<UBorder>();
	Background->SetBrushColor(FLinearColor(0.f, 0.f, 0.f, 0.88f));
	Background->SetHorizontalAlignment(HAlign_Center);
	Background->SetVerticalAlignment(VAlign_Center);
	Panel = Background;
	UCanvasPanelSlot* PanelSlot = Canvas->AddChildToCanvas(Panel);
	PanelSlot->SetAnchors(FAnchors(0.f, 0.f, 1.f, 1.f));
	PanelSlot->SetOffsets(FMargin(0.f));

	UVerticalBox* Column = WidgetTree->ConstructWidget<UVerticalBox>();
	USizeBox* ReadingArea = WidgetTree->ConstructWidget<USizeBox>();
	ReadingArea->SetWidthOverride(960.f);
	ReadingArea->SetContent(Column);
	Background->SetPadding(FMargin(56.f, 20.f));
	Background->SetContent(ReadingArea);
	PanelTitle = MakeText(WidgetTree, 32, Accent);
	PanelBody = MakeText(WidgetTree, 18, White);
	PanelBody->SetAutoWrapText(true);
	PanelBody->SetLineHeightPercentage(1.3f);
	PanelHint = MakeText(WidgetTree, 16, Dim);
	Column->AddChildToVerticalBox(PanelTitle)->SetPadding(FMargin(0.f, 0.f, 0.f, 28.f));
	Column->AddChildToVerticalBox(PanelBody);
	Column->AddChildToVerticalBox(PanelHint)->SetPadding(FMargin(0.f, 36.f, 0.f, 0.f));
}

void UJamHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SetVisibility(ESlateVisibility::HitTestInvisible);

	if (AJamPlayerController* Player = GetJamPlayer())
	{
		Player->OnScreenChanged.AddUniqueDynamic(this, &UJamHUDWidget::HandleScreenChanged);
		Player->GetInteraction()->OnFocusChanged.AddUniqueDynamic(this, &UJamHUDWidget::HandleFocusChanged);
		Player->GetInteraction()->OnFeedback.AddUniqueDynamic(this, &UJamHUDWidget::HandleFeedback);
		HandleScreenChanged(Player->GetScreen());
	}
	GetGameInstance()->GetSubsystem<UInventorySubsystem>()->OnInventoryChanged.AddUniqueDynamic(this, &UJamHUDWidget::HandleInventoryChanged);

	SetTextOrHide(PromptText, FText::GetEmpty());
	SetTextOrHide(MessageText, FText::GetEmpty());
	HandleInventoryChanged();
}

void UJamHUDWidget::NativeDestruct()
{
	// O inventario sobrevive ao mapa; o HUD nao.
	if (const UGameInstance* Game = GetGameInstance())
	{
		Game->GetSubsystem<UInventorySubsystem>()->OnInventoryChanged.RemoveAll(this);
	}
	Super::NativeDestruct();
}

void UJamHUDWidget::HandleFocusChanged(AActor* Target, FText Prompt)
{
	SetTextOrHide(PromptText, Target ? FText::Format(LOCTEXT("PromptFormat", "[E] {0}"), Prompt) : FText::GetEmpty());
}

void UJamHUDWidget::HandleFeedback(FJamInteractionResult Result)
{
	if (Result.Message.IsEmpty())
	{
		return;
	}
	SetTextOrHide(MessageText, Result.Message);
	GetWorld()->GetTimerManager().SetTimer(MessageTimer, FTimerDelegate::CreateWeakLambda(this, [this]
	{
		SetTextOrHide(MessageText, FText::GetEmpty());
	}), MessageSeconds, false);
}

void UJamHUDWidget::HandleInventoryChanged()
{
	const UInventorySubsystem* Inventory = GetGameInstance()->GetSubsystem<UInventorySubsystem>();
	const UItemDefinition* Item = Inventory->GetSelectedItem();
	const int32 Count = Inventory->GetItems().Num();

	FText Label;
	if (Item)
	{
		Label = Count > 1
			? FText::Format(LOCTEXT("ItemOfMany", "{0}  ({1}/{2})"), Item->DisplayName, Inventory->GetSelectedIndex() + 1, Count)
			: Item->DisplayName;
	}
	SetTextOrHide(ItemText, Label);
	SetVisible(ItemUsedMark, Item && Inventory->IsUsed(Item));

	UTexture2D* Icon = Item ? Item->Icon.Get() : nullptr;
	if (ItemIcon && Icon)
	{
		ItemIcon->SetBrushFromTexture(Icon);
		ItemIcon->SetDesiredSizeOverride(FVector2D(96, 96));
	}
	SetVisible(ItemIcon, Icon != nullptr);
}

void UJamHUDWidget::HandleScreenChanged(EJamScreen Screen)
{
	const bool bIntro = Screen == EJamScreen::Intro;
	const bool bPanel = bIntro || Screen == EJamScreen::Document || Screen == EJamScreen::Journal || Screen == EJamScreen::Completed;
	SetVisible(Panel, bPanel);
	SetVisible(Crosshair, Screen == EJamScreen::Gameplay);
	if (!bPanel)
	{
		return;
	}

	if (UBorder* Background = Cast<UBorder>(Panel))
	{
		// Na abertura, o quarto ainda nao aparece.
		Background->SetBrushColor(FLinearColor(0.003f, 0.012f, 0.024f, bIntro ? 1.f : 0.94f));
	}

	FText Title, Body, Hint;
	if (bIntro)
	{
		Body = GetJamPlayer()->GetIntroText();
		Hint = LOCTEXT("IntroHint", "[E / Clique] Continuar   [Esc] Pular");
	}
	else if (Screen == EJamScreen::Completed)
	{
		Title = LOCTEXT("CompletedTitle", "O cofre está aberto");
		Body = LOCTEXT("CompletedBody", "Fim do protótipo. Obrigado por jogar.");
		Hint = LOCTEXT("CompletedHint", "[E] Jogar novamente   [Esc] Menu principal");
	}
	else
	{
		const UDocumentDefinition* Document = GetJamPlayer()->GetShownDocument();
		Title = Document ? Document->Title : LOCTEXT("JournalTitle", "Diário");
		Body = Document ? Document->Body : LOCTEXT("JournalEmpty", "Nenhum documento encontrado.");
		Hint = LOCTEXT("CloseHint", "[E] Fechar");
		if (Screen == EJamScreen::Journal && Document)
		{
			const TArray<UDocumentDefinition*> Documents = GetGameInstance()->GetSubsystem<UJournalSubsystem>()->GetDocuments();
			Hint = FText::Format(LOCTEXT("JournalHint", "{0}/{1}   [Scroll] Trocar   [Tab] Fechar"),
				Documents.IndexOfByKey(Document) + 1, Documents.Num());
		}
	}
	SetTextOrHide(PanelTitle, Title);
	SetTextOrHide(PanelBody, Body);
	SetTextOrHide(PanelHint, Hint);
}

AJamPlayerController* UJamHUDWidget::GetJamPlayer() const
{
	return Cast<AJamPlayerController>(GetOwningPlayer());
}

#undef LOCTEXT_NAMESPACE
