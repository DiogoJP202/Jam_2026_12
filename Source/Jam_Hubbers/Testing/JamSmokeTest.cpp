#include "Testing/JamSmokeTest.h"
#include "Engine/GameInstance.h"
#include "Framework/Application/SlateApplication.h"
#include "Engine/World.h"
#include "Components/CapsuleComponent.h"
#include "EngineUtils.h"
#include "GameFramework/Character.h"
#include "GenericPlatform/GenericPlatformInputDeviceMapper.h"
#include "InputKeyEventArgs.h"
#include "Interaction/InteractionComponent.h"
#include "Jam_Hubbers.h"
#include "Player/JamPlayerController.h"
#include "Systems/InventorySubsystem.h"
#include "Systems/JournalSubsystem.h"
#include "Systems/ProgressSubsystem.h"
#include "Systems/TimelineSubsystem.h"
#include "UnrealClient.h"

namespace
{
	struct FSmokeStep
	{
		/** Actor Tag do alvo. */
		const TCHAR* Target;
		/** Fato que deve existir depois. Nulo: a interacao deve falhar. */
		const TCHAR* ExpectedFact;
		/** Epoca esperada ao terminar. */
		EJamPeriod ExpectedPeriod;
	};

	const FSmokeStep Steps[] =
	{
		{ TEXT("Slice.Safe"), nullptr, EJamPeriod::Cyberpunk },
		{ TEXT("Slice.Door"), nullptr, EJamPeriod::Cyberpunk },
		{ TEXT("Slice.Panel"), nullptr, EJamPeriod::Cyberpunk },
		{ TEXT("Slice.Note"), TEXT("Doc.Teste.Nota"), EJamPeriod::Cyberpunk },
		{ TEXT("Slice.Door"), TEXT("Period.Devastation"), EJamPeriod::Devastation },
		{ TEXT("Slice.Fuse"), TEXT("Item.Teste.Fusivel"), EJamPeriod::Devastation },
		{ TEXT("Slice.Door"), TEXT("Period.Recovery"), EJamPeriod::Recovery },
		// O cofre existe nas tres epocas, e o estado e um so.
		{ TEXT("Slice.Safe"), nullptr, EJamPeriod::Recovery },
		{ TEXT("Slice.Door"), TEXT("Period.Cyberpunk"), EJamPeriod::Cyberpunk },
		{ TEXT("Slice.Panel"), TEXT("Puzzle.Teste.Painel"), EJamPeriod::Cyberpunk },
		{ TEXT("Slice.Door"), TEXT("Period.Recovery"), EJamPeriod::Recovery },
		// So existe porque o painel foi ligado em outra epoca.
		{ TEXT("Slice.Code"), TEXT("Doc.Teste.Codigo"), EJamPeriod::Recovery },
		{ TEXT("Slice.Safe"), TEXT("Game.Completed"), EJamPeriod::Recovery },	};

	/** Teclas conferidas antes da slice, na ordem: diario abre, fecha, agacha, levanta, anda. */
	const TArray<FKey>& GetKeyChecks()
	{
		static const TArray<FKey> Keys = { EKeys::Tab, EKeys::Tab, EKeys::LeftControl, EKeys::LeftControl, EKeys::W };
		return Keys;
	}

	struct FMenuStep
	{
		/** Tela esperada antes de apertar a tecla. */
		EJamScreen Screen;
		FKey Key;
		/** Imagem tirada ja com o efeito da tecla. */
		const TCHAR* Shot = nullptr;
	};

	/** Um roteiro por passagem pelo mapa: inicio, depois de "Jogar novamente", depois de "Menu principal". */
	const TArray<FMenuStep>& GetMenuSteps(int32 Pass)
	{
		static const TArray<FMenuStep> Scripts[] =
		{
			{
				{ EJamScreen::MainMenu, EKeys::Enter, TEXT("Menu") },
				{ EJamScreen::Intro, EKeys::E },
				{ EJamScreen::Intro, EKeys::E },
				{ EJamScreen::Intro, EKeys::LeftMouseButton, TEXT("Abertura") },
				{ EJamScreen::Intro, EKeys::E },
				{ EJamScreen::Gameplay, EKeys::Escape },
				{ EJamScreen::Paused, EKeys::Escape, TEXT("Pausa") },
				{ EJamScreen::Gameplay, EKeys::Escape },
				{ EJamScreen::Paused, EKeys::Enter },
				{ EJamScreen::Gameplay, FKey() },
			},
			{
				{ EJamScreen::Gameplay, EKeys::Escape },
				{ EJamScreen::Paused, EKeys::Down },
				{ EJamScreen::Paused, EKeys::Down, TEXT("PausaFoco") },
				{ EJamScreen::Paused, EKeys::Enter },
			},
			{
				{ EJamScreen::MainMenu, EKeys::Down },
				{ EJamScreen::MainMenu, EKeys::Enter },
			},
		};
		return Scripts[Pass];
	}

	constexpr double StepTimeout = 20.0;
	/** Perto o bastante para alcancar; longe o bastante para nao alcancar. */
	constexpr float NearDistance = 80.f;
	constexpr float FarDistance = 250.f;

	constexpr int32 LastPass = 2;

	/** Passagem atual pelo mapa; sobrevive ao recarregamento. */
	int32 Pass = 0;
}

void UJamSmokeTest::BeginPlay()
{
	Super::BeginPlay();
	StepStartTime = FPlatformTime::Seconds();
	const double FirstAdvance = StepStartTime + 2.0;
	Ticker = FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateWeakLambda(this, [this, FirstAdvance](float)
	{
		if (FPlatformTime::Seconds() >= FirstAdvance)
		{
			Advance();
		}
		return true;
	}), 0.25f);
}

void UJamSmokeTest::EndPlay(const EEndPlayReason::Type Reason)
{
	FTSTicker::RemoveTicker(Ticker);
	if (Reason == EEndPlayReason::Quit && Pass == LastPass && MenuStep == GetMenuSteps(Pass).Num())
	{
		UE_LOG(LogJam, Display, TEXT("JAMSMOKE RESULT: PASS (menus, slice completa, reinicio limpo e saida)"));
		GLog->Flush();
	}
	Super::EndPlay(Reason);
}
AJamPlayerController* UJamSmokeTest::GetPlayer() const
{
	return CastChecked<AJamPlayerController>(GetOwner());
}

bool UJamSmokeTest::AimAt(FName ActorTag, float Distance) const
{
	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		if (It->ActorHasTag(ActorTag))
		{
			const FVector Target = It->GetComponentsBoundingBox().GetCenter();
			if (Distance > 0.f)
			{
				APawn* Pawn = GetPlayer()->GetPawn();
				FVector Position = Target + It->GetActorForwardVector() * Distance;
				Position.Z = Pawn->GetActorLocation().Z;
				Pawn->SetActorLocation(Position, false, nullptr, ETeleportType::TeleportPhysics);
			}

			FVector Eye;
			FRotator Unused;
			GetPlayer()->GetPlayerViewPoint(Eye, Unused);
			GetPlayer()->SetControlRotation((Target - Eye).Rotation());
			return true;
		}
	}
	return false;
}

FVector UJamSmokeTest::GetEyeOffset() const
{
	FVector Eye;
	FRotator Unused;
	GetPlayer()->GetPlayerViewPoint(Eye, Unused);
	return GetPlayer()->GetCharacter()->GetActorTransform().InverseTransformPosition(Eye);
}

float UJamSmokeTest::GetEyeHeight() const
{
	return GetEyeOffset().Z + GetPlayer()->GetCharacter()->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
}

void UJamSmokeTest::Advance()
{
	const UGameInstance* Game = GetWorld()->GetGameInstance();
	const UProgressSubsystem* Progress = Game->GetSubsystem<UProgressSubsystem>();
	const UTimelineSubsystem* Timeline = Game->GetSubsystem<UTimelineSubsystem>();
	AJamPlayerController* Player = GetPlayer();

	if (FPlatformTime::Seconds() - StepStartTime > StepTimeout)
	{
		Fail(FString::Printf(TEXT("tempo esgotado no passo %d"), Step));
		return;
	}
	if (TypedKey.IsValid())
	{
		const FKeyEvent Event(TypedKey, FModifierKeysState(), 0, false, 0, 0);
		TypedKey = FKey();
		FSlateApplication::Get().ProcessKeyUpEvent(Event);
		return;
	}
	if (HeldKey.IsValid())
	{
		// Andando, a animacao balanca a camera: ela precisa continuar dentro do corpo, ou atravessaria paredes.
		const float Margin = Player->GetCharacter()->GetCapsuleComponent()->GetScaledCapsuleRadius() - GetEyeOffset().Size2D();
		if (HeldKey == EKeys::W)
		{
			UE_LOG(LogJam, Display, TEXT("JAMSMOKE camera andando: folga de %.1f cm ate a borda do corpo"), Margin);
			if (Margin < 15.f)
			{
				Fail(TEXT("a camera chega perto demais da borda do corpo"));
				return;
			}
		}
		ReleaseKey();
		return;
	}
	if (Timeline->IsTransitioning() || !Player->GetPawn())
	{
		return;
	}
	if (!PendingKeys.IsEmpty())
	{
		const FKey Key = PendingKeys[0];
		PendingKeys.RemoveAt(0);
		TypeKey(Key);
		return;
	}
	if (AnswerScreen())
	{
		return;
	}
	if (Pass > 0 && MenuStep == 0)
	{
		const bool bClean = Progress->GetFacts().Num() == 1
			&& Progress->HasFact(JamTags::Period_Cyberpunk)
			&& Game->GetSubsystem<UInventorySubsystem>()->GetItems().IsEmpty()
			&& Game->GetSubsystem<UJournalSubsystem>()->GetDocuments().IsEmpty();
		if (!bClean)
		{
			Fail(TEXT("a nova partida nao limpou o estado"));
			return;
		}
	}
	if (AdvanceMenus() || Pass > 0)
	{
		return;
	}
	if (KeyCheck <= GetKeyChecks().Num())
	{
		const ACharacter* Character = Player->GetCharacter();
		const bool bOk = KeyCheck == 0
			|| (KeyCheck == 1 && Player->GetScreen() == EJamScreen::Journal)
			|| (KeyCheck == 2 && Player->GetScreen() == EJamScreen::Gameplay)
			|| (KeyCheck == 3 && Character->IsCrouched() && GetEyeHeight() < StandingEyeHeight - 60.f)
			|| (KeyCheck == 4 && !Character->IsCrouched() && GetEyeHeight() > StandingEyeHeight - 10.f)
			|| (KeyCheck == 5 && FVector::Dist2D(KeyCheckLocation, Character->GetActorLocation()) > 10.f);
		if (!bOk)
		{
			Fail(FString::Printf(TEXT("a tecla %s nao teve efeito (conferencia %d)"), *GetKeyChecks()[KeyCheck - 1].ToString(), KeyCheck));
			return;
		}
		if (KeyCheck == 0)
		{
			StandingEyeHeight = GetEyeHeight();
		}
		const FVector Offset = GetEyeOffset();
		UE_LOG(LogJam, Display, TEXT("JAMSMOKE camera %d: altura %.0f, frente %.1f, lado %.1f, raio do corpo %.0f"), KeyCheck,
			GetEyeHeight(), Offset.X, Offset.Y, Character->GetCapsuleComponent()->GetScaledCapsuleRadius());
		if (KeyCheck == 3)
		{
			Screenshot(TEXT("Agachado"));
		}
		if (KeyCheck < GetKeyChecks().Num())
		{
			KeyCheckLocation = Character->GetActorLocation();
			PressKey(GetKeyChecks()[KeyCheck]);
		}
		else
		{
			UE_LOG(LogJam, Display, TEXT("JAMSMOKE teclas Tab, Ctrl e W ok"));
		}
		++KeyCheck;
		return;
	}

	// De longe, o primeiro alvo nao pode entrar em foco.
	if (ReachCheck < 4)
	{
		AimAt(Steps[0].Target, ReachCheck == 0 ? FarDistance : 0.f);
		if (++ReachCheck == 4 && Player->GetInteraction()->GetFocusedActor())
		{
			Fail(TEXT("a interacao alcanca longe demais"));
		}
		return;
	}

	if (Step == UE_ARRAY_COUNT(Steps))
	{
		if (Player->GetScreen() == EJamScreen::Completed)
		{
			Screenshot(TEXT("Final"));
			++Pass;
			PressKey(EKeys::E);
		}
		return;
	}

	const FSmokeStep& Current = Steps[Step];
	if (AimTicks == 0)
	{
		// Se a interacao anterior abriu um documento, fecha antes de seguir.
		if (Player->GetScreen() == EJamScreen::Document)
		{
			Screenshot(TEXT("Documento"));
			PressKey(EKeys::E);
			return;
		}
		if (!AimAt(Current.Target, NearDistance))
		{
			Fail(FString::Printf(TEXT("ator com a tag %s nao encontrado"), Current.Target));
			return;
		}
		++AimTicks;
		return;
	}
	// A camera se desloca com a rotacao: corrige a mira mais duas vezes antes de interagir.
	if (AimTicks < 3)
	{
		AimAt(Current.Target, 0.f);
		++AimTicks;
		return;
	}

	if (AimTicks == 3)
	{
		if (!Player->GetInteraction()->GetFocusedActor())
		{
			Fail(FString::Printf(TEXT("%s nao entrou na mira"), Current.Target));
			return;
		}
		Screenshot(*FString::Printf(TEXT("Passo%02d"), Step));
		PressKey(EKeys::E);
		++AimTicks;
		return;
	}

	const FGameplayTag Fact = Current.ExpectedFact ? FGameplayTag::RequestGameplayTag(Current.ExpectedFact, false) : FGameplayTag();
	const bool bFactOk = !Current.ExpectedFact || Progress->HasFact(Fact);
	if (!bFactOk || Timeline->GetCurrentPeriod() != Current.ExpectedPeriod)
	{
		Fail(FString::Printf(TEXT("%s: fato ou epoca inesperados"), Current.Target));
		return;
	}
	const bool bPanelOn = Progress->HasFact(FGameplayTag::RequestGameplayTag(TEXT("Puzzle.Teste.Painel"), false));
	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		if (It->ActorHasTag(TEXT("Slice.Code")) && It->IsHidden() == bPanelOn)
		{
			Fail(TEXT("o bilhete com a senha so deve aparecer depois do painel"));
			return;
		}
	}
	const UInventorySubsystem* Inventory = Game->GetSubsystem<UInventorySubsystem>();
	if (bPanelOn && !Inventory->IsUsed(Inventory->GetSelectedItem()))
	{
		Fail(TEXT("o item usado deveria continuar no inventario, com o X"));
		return;
	}
	UE_LOG(LogJam, Display, TEXT("JAMSMOKE passo %d ok: %s"), Step, Current.Target);
	++Step;
	AimTicks = 0;
	StepStartTime = FPlatformTime::Seconds();
}

bool UJamSmokeTest::AnswerScreen()
{
	const EJamScreen Screen = GetPlayer()->GetScreen();
	if (Screen == EJamScreen::Travel)
	{
		const TArray<EJamPeriod> Destinations = GetWorld()->GetGameInstance()->GetSubsystem<UTimelineSubsystem>()->GetDestinations();
		const int32 Index = Destinations.Find(Steps[Step].ExpectedPeriod);
		if (Index == INDEX_NONE)
		{
			Fail(TEXT("a porta nao oferece a epoca esperada"));
			return true;
		}
		Screenshot(TEXT("Viagem"));
		PendingKeys.Init(EKeys::Down, Index);
		PendingKeys.Add(EKeys::Enter);
		return true;
	}
	if (Screen == EJamScreen::Keypad)
	{
		Screenshot(CodeTries == 0 ? TEXT("Teclado") : TEXT("TecladoErro"));
		if (CodeTries == 0)
		{
			// Errada de proposito. O primeiro digito sai do botao em foco; os outros, do teclado.
			PendingKeys = { EKeys::Enter, EKeys::Two, EKeys::Three, EKeys::Four };
		}
		else if (CodeTries == 1)
		{
			PendingKeys = { EKeys::Four, EKeys::NumPadZero, EKeys::Nine, EKeys::BackSpace, EKeys::Seven, EKeys::One };
		}
		else
		{
			Fail(TEXT("o cofre recusou a senha certa"));
		}
		++CodeTries;
		return true;
	}
	return false;
}

bool UJamSmokeTest::AdvanceMenus()
{
	const TArray<FMenuStep>& Script = GetMenuSteps(Pass);
	if (MenuStep >= Script.Num())
	{
		return false;
	}

	const FMenuStep& Current = Script[MenuStep];
	const bool bShouldPause = Current.Screen == EJamScreen::Paused;
	if (GetPlayer()->GetScreen() != Current.Screen || GetPlayer()->IsPaused() != bShouldPause)
	{
		Fail(FString::Printf(TEXT("menu: passagem %d, passo %d, tela %s, esperada %s"), Pass, MenuStep,
			*UEnum::GetValueAsString(GetPlayer()->GetScreen()), *UEnum::GetValueAsString(Current.Screen)));
		return true;
	}

	UE_LOG(LogJam, Display, TEXT("JAMSMOKE menu ok: passagem %d, passo %d, %s"), Pass, MenuStep, *UEnum::GetValueAsString(Current.Screen));
	if (Current.Shot)
	{
		Screenshot(Current.Shot);
	}
	++MenuStep;
	StepStartTime = FPlatformTime::Seconds();
	if (Pass == 1 && MenuStep == Script.Num())
	{
		++Pass;
		MenuStep = 0;
	}
	if (Current.Key == EKeys::LeftMouseButton)
	{
		PressKey(Current.Key);
	}
	else if (Current.Key.IsValid())
	{
		TypeKey(Current.Key);
	}
	return true;
}

void UJamSmokeTest::TypeKey(const FKey& Key)
{
	TypedKey = Key;
	FSlateApplication::Get().ProcessKeyDownEvent(FKeyEvent(Key, FModifierKeysState(), 0, false, 0, 0));
}

void UJamSmokeTest::PressKey(const FKey& Key)
{
	HeldKey = Key;
	GetPlayer()->InputKey(FInputKeyEventArgs(nullptr, IPlatformInputDeviceMapper::Get().GetDefaultInputDevice(), Key, IE_Pressed, FPlatformTime::Cycles64()));
}

void UJamSmokeTest::ReleaseKey()
{
	if (HeldKey.IsValid())
	{
		GetPlayer()->InputKey(FInputKeyEventArgs(nullptr, IPlatformInputDeviceMapper::Get().GetDefaultInputDevice(), HeldKey, IE_Released, FPlatformTime::Cycles64()));
		HeldKey = FKey();
	}
}

void UJamSmokeTest::Screenshot(const TCHAR* Name) const
{
	FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir() / TEXT("JamSmoke") / Name, true, false);
}

void UJamSmokeTest::Fail(const FString& Reason)
{
	FTSTicker::RemoveTicker(Ticker);
	UE_LOG(LogJam, Display, TEXT("JAMSMOKE RESULT: FAIL (%s)"), *Reason);
	GLog->Flush();
	FPlatformMisc::RequestExitWithStatus(false, 1);
}
