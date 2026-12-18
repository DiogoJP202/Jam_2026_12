#include "UI/JamChoiceWidgets.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/UniformGridPanel.h"
#include "Components/UniformGridSlot.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Engine/GameInstance.h"
#include "InputCoreTypes.h"
#include "JamSettings.h"
#include "Player/JamPlayerController.h"
#include "Systems/TimelineSubsystem.h"

#define LOCTEXT_NAMESPACE "Jam"

namespace
{
	const FLinearColor TitleColor(0.52f, 1.f, 0.91f);
	const FLinearColor ErrorColor(1.f, 0.32f, 0.21f);
}

// --- Viagem

void UJamTravelWidget::BuildDefaultLayout()
{
	UVerticalBox* Column = MakeColumn();
	Column->AddChildToVerticalBox(MakeLabel(LOCTEXT("TravelTitle", "Para quando?"), 32, TitleColor))->SetPadding(FMargin(0.f, 0.f, 0.f, 40.f));

	CyberpunkButton = MakeButton("CyberpunkButton", FText::GetEmpty());
	DevastationButton = MakeButton("DevastationButton", FText::GetEmpty());
	RecoveryButton = MakeButton("RecoveryButton", FText::GetEmpty());
	StayButton = MakeButton("StayButton", LOCTEXT("TravelStay", "Ficar aqui"));
	for (UButton* Button : GetButtons())
	{
		Column->AddChildToVerticalBox(Button)->SetPadding(FMargin(0.f, 6.f));
	}
}

void UJamTravelWidget::NativeConstruct()
{
	Super::NativeConstruct();
	for (UButton* Button : GetPeriodButtons())
	{
		if (Button)
		{
			Button->OnClicked.AddUniqueDynamic(this, &UJamTravelWidget::HandlePeriod);
		}
	}
	if (StayButton)
	{
		StayButton->OnClicked.AddUniqueDynamic(this, &UJamTravelWidget::HandleStay);
	}
}

void UJamTravelWidget::ShowFor(EJamScreen Screen)
{
	UButton* First = nullptr;
	if (Screen == EJamScreen::Travel)
	{
		const TArray<EJamPeriod> Destinations = GetGameInstance()->GetSubsystem<UTimelineSubsystem>()->GetDestinations();
		const TArray<UButton*> Buttons = GetPeriodButtons();
		for (int32 Index = 0; Index < Buttons.Num(); ++Index)
		{
			const EJamPeriod Period = static_cast<EJamPeriod>(Index);
			const bool bAvailable = Destinations.Contains(Period);
			SetShown(Buttons[Index], bAvailable);
			if (Buttons[Index] && bAvailable)
			{
				First = First ? First : Buttons[Index];
				if (UTextBlock* Label = Cast<UTextBlock>(Buttons[Index]->GetContent()))
				{
					Label->SetText(GetDefault<UJamSettings>()->GetPeriodName(Period));
				}
			}
		}
		First = First ? First : StayButton.Get();
	}
	Open(First);
}

TArray<UButton*> UJamTravelWidget::GetButtons() const
{
	TArray<UButton*> Buttons = GetPeriodButtons();
	Buttons.Add(StayButton);
	Buttons.Remove(nullptr);
	return Buttons;
}

void UJamTravelWidget::HandlePeriod()
{
	const int32 Index = GetPeriodButtons().Find(FocusedButton);
	if (Index != INDEX_NONE)
	{
		GetJamPlayer()->TravelTo(static_cast<EJamPeriod>(Index));
	}
}

void UJamTravelWidget::HandleStay()
{
	GetJamPlayer()->CloseScreen();
}

// --- Teclado numerico

void UJamKeypadWidget::BuildDefaultLayout()
{
	UVerticalBox* Column = MakeColumn();
	DisplayText = MakeLabel(FText::GetEmpty(), 40, TitleColor);
	MessageText = MakeLabel(FText::GetEmpty(), 16, ErrorColor);
	Column->AddChildToVerticalBox(DisplayText);
	Column->AddChildToVerticalBox(MessageText)->SetPadding(FMargin(0.f, 8.f, 0.f, 20.f));

	UUniformGridPanel* Grid = WidgetTree->ConstructWidget<UUniformGridPanel>();
	Grid->SetSlotPadding(FMargin(5.f, 5.f));
	Column->AddChildToVerticalBox(Grid);
	for (int32 Digit = 0; Digit < 10; ++Digit)
	{
		UButton* Button = MakeButton(*FString::Printf(TEXT("Digit%d"), Digit), FText::AsNumber(Digit));
		Grid->AddChildToUniformGrid(Button, Digit == 0 ? 3 : (Digit - 1) / 3, Digit == 0 ? 1 : (Digit - 1) % 3)->SetHorizontalAlignment(HAlign_Fill);
	}
	EraseButton = MakeButton("EraseButton", LOCTEXT("KeypadErase", "Apagar"));
	LeaveButton = MakeButton("LeaveButton", LOCTEXT("KeypadLeave", "Sair"));
	Grid->AddChildToUniformGrid(EraseButton, 3, 0)->SetHorizontalAlignment(HAlign_Fill);
	Grid->AddChildToUniformGrid(LeaveButton, 3, 2)->SetHorizontalAlignment(HAlign_Fill);
}

void UJamKeypadWidget::NativeConstruct()
{
	Super::NativeConstruct();
	for (int32 Digit = 0; Digit < 10; ++Digit)
	{
		if (UButton* Button = FindDigit(Digit))
		{
			Button->OnClicked.AddUniqueDynamic(this, &UJamKeypadWidget::HandleDigit);
		}
	}
	if (EraseButton)
	{
		EraseButton->OnClicked.AddUniqueDynamic(this, &UJamKeypadWidget::HandleErase);
	}
	if (LeaveButton)
	{
		LeaveButton->OnClicked.AddUniqueDynamic(this, &UJamKeypadWidget::HandleLeave);
	}
}

void UJamKeypadWidget::ShowFor(EJamScreen Screen)
{
	const bool bOpen = Screen == EJamScreen::Keypad;
	if (bOpen)
	{
		Entered.Reset();
		Refresh(FText::GetEmpty());
	}
	Open(bOpen ? FindDigit(1) : nullptr);
}

TArray<UButton*> UJamKeypadWidget::GetButtons() const
{
	TArray<UButton*> Buttons = { EraseButton, LeaveButton };
	for (int32 Digit = 0; Digit < 10; ++Digit)
	{
		Buttons.Add(FindDigit(Digit));
	}
	Buttons.Remove(nullptr);
	return Buttons;
}

UButton* UJamKeypadWidget::FindDigit(int32 Digit) const
{
	return Cast<UButton>(WidgetTree->FindWidget(*FString::Printf(TEXT("Digit%d"), Digit)));
}

FReply UJamKeypadWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	static const FKey Row[] = { EKeys::Zero, EKeys::One, EKeys::Two, EKeys::Three, EKeys::Four, EKeys::Five, EKeys::Six, EKeys::Seven, EKeys::Eight, EKeys::Nine };
	static const FKey Pad[] = { EKeys::NumPadZero, EKeys::NumPadOne, EKeys::NumPadTwo, EKeys::NumPadThree, EKeys::NumPadFour, EKeys::NumPadFive, EKeys::NumPadSix, EKeys::NumPadSeven, EKeys::NumPadEight, EKeys::NumPadNine };

	const FKey Key = InKeyEvent.GetKey();
	for (int32 Digit = 0; Digit < 10; ++Digit)
	{
		if (Key == Row[Digit] || Key == Pad[Digit])
		{
			if (!InKeyEvent.IsRepeat())
			{
				AddDigit(Digit);
			}
			return FReply::Handled();
		}
	}
	if (Key == EKeys::BackSpace)
	{
		HandleErase();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UJamKeypadWidget::AddDigit(int32 Digit)
{
	Entered.AppendInt(Digit);
	if (Entered.Len() < GetJamPlayer()->GetCodeLength())
	{
		GetJamPlayer()->PlayFeedback(EJamSound::Confirm);
		Refresh(FText::GetEmpty());
	}
	else if (!GetJamPlayer()->SubmitCode(Entered))
	{
		Entered.Reset();
		Refresh(LOCTEXT("KeypadWrong", "Código incorreto"));
	}
}

void UJamKeypadWidget::Refresh(const FText& Message)
{
	if (DisplayText)
	{
		FString Text;
		for (int32 Index = 0; Index < GetJamPlayer()->GetCodeLength(); ++Index)
		{
			Text += Index > 0 ? TEXT(" ") : TEXT("");
			Text += Entered.IsValidIndex(Index) ? Entered.Mid(Index, 1) : FString(TEXT("_"));
		}
		DisplayText->SetText(FText::FromString(Text));
	}
	if (MessageText)
	{
		// Um espaco mantem a altura da linha, e os botoes nao pulam.
		MessageText->SetText(Message.IsEmpty() ? INVTEXT(" ") : Message);
	}
}

void UJamKeypadWidget::HandleDigit()
{
	for (int32 Digit = 0; Digit < 10; ++Digit)
	{
		if (FocusedButton && FocusedButton == FindDigit(Digit))
		{
			AddDigit(Digit);
			return;
		}
	}
}

void UJamKeypadWidget::HandleErase()
{
	GetJamPlayer()->PlayFeedback(EJamSound::Confirm);
	Entered.LeftChopInline(1);
	Refresh(FText::GetEmpty());
}

void UJamKeypadWidget::HandleLeave()
{
	GetJamPlayer()->CloseScreen();
}

#undef LOCTEXT_NAMESPACE
