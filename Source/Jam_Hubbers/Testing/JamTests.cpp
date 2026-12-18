#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Data/DocumentDefinition.h"
#include "Data/ItemDefinition.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Interaction/JamObjects.h"
#include "Systems/InventorySubsystem.h"
#include "Systems/JournalSubsystem.h"
#include "Systems/ProgressSubsystem.h"
#include "Systems/TimelineSubsystem.h"

namespace
{
	/** GameInstance com mundo proprio, sem mapa nem jogador. */
	struct FJamTestGame
	{
		FJamTestGame()
		{
			Game = NewObject<UGameInstance>(GEngine);
			Game->AddToRoot();
			Game->InitializeStandalone();
			World = Game->GetWorld();
			World->InitializeActorsForPlay(FURL());
			World->BeginPlay();
			Progress = Game->GetSubsystem<UProgressSubsystem>();
			Inventory = Game->GetSubsystem<UInventorySubsystem>();
			Journal = Game->GetSubsystem<UJournalSubsystem>();
			Timeline = Game->GetSubsystem<UTimelineSubsystem>();
		}

		~FJamTestGame()
		{
			Game->Shutdown();
			World->DestroyWorld(false);
			GEngine->DestroyWorldContext(World);
			Game->RemoveFromRoot();
		}

		UItemDefinition* MakeItem(FGameplayTag Tag = FGameplayTag()) const
		{
			UItemDefinition* Item = NewObject<UItemDefinition>(Game);
			Item->ItemTag = Tag;
			return Item;
		}

		UGameInstance* Game;
		UWorld* World;
		UProgressSubsystem* Progress;
		UInventorySubsystem* Inventory;
		UJournalSubsystem* Journal;
		UTimelineSubsystem* Timeline;
	};

	constexpr EAutomationTestFlags JamTestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FJamInventoryTest, "Jam.Inventario", JamTestFlags)
bool FJamInventoryTest::RunTest(const FString&)
{
	FJamTestGame T;
	UItemDefinition* A = T.MakeItem();
	UItemDefinition* B = T.MakeItem();
	UItemDefinition* C = T.MakeItem();

	TestFalse("Item nulo nao entra", T.Inventory->AddItem(nullptr));
	TestTrue("Item entra", T.Inventory->AddItem(A));
	TestFalse("Item repetido nao entra", T.Inventory->AddItem(A));
	T.Inventory->AddItem(B);
	T.Inventory->AddItem(C);
	TestTrue("Ultimo coletado fica selecionado", T.Inventory->GetSelectedItem() == C);

	T.Inventory->CycleSelection(1);
	TestTrue("Scroll da a volta", T.Inventory->GetSelectedItem() == A);
	T.Inventory->CycleSelection(-1);
	TestTrue("Scroll volta", T.Inventory->GetSelectedItem() == C);

	TestTrue("Consome item nao selecionado", T.Inventory->ConsumeItem(A));
	TestTrue("Selecao continua no mesmo item", T.Inventory->GetSelectedItem() == C);
	T.Inventory->ConsumeItem(C);
	TestTrue("Selecao passa ao que sobrou", T.Inventory->GetSelectedItem() == B);
	TestTrue("Item consumido consta como usado", T.Inventory->WasUsed(C));
	TestFalse("Item usado nao volta", T.Inventory->AddItem(C));
	T.Inventory->ConsumeItem(B);
	TestNull("Inventario vazio nao tem selecao", T.Inventory->GetSelectedItem());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FJamProgressTest, "Jam.Progressao", JamTestFlags)
bool FJamProgressTest::RunTest(const FString&)
{
	FJamTestGame T;
	FJamCondition Condition;
	Condition.RequiredFacts.AddTag(JamTags::Period_Devastation);
	Condition.RequiredFacts.AddTag(JamTags::Period_Recovery);
	Condition.BlockedFacts.AddTag(JamTags::Game_Completed);

	TestFalse("Fato invalido nao entra", T.Progress->AddFact(FGameplayTag()));
	T.Progress->AddFact(JamTags::Period_Devastation);
	TestFalse("Condicao incompleta falha", T.Progress->MeetsCondition(Condition));
	T.Progress->AddFact(JamTags::Period_Recovery);
	TestTrue("Condicao completa passa", T.Progress->MeetsCondition(Condition));
	TestFalse("Fato repetido nao entra", T.Progress->AddFact(JamTags::Period_Recovery));
	T.Progress->AddFact(JamTags::Game_Completed);
	TestFalse("Fato bloqueador impede", T.Progress->MeetsCondition(Condition));

	UItemDefinition* Item = T.MakeItem();
	T.Inventory->AddItem(Item);
	T.Journal->OpenDocument(NewObject<UDocumentDefinition>(T.Game));
	T.Progress->ResetRun();
	TestTrue("Reinicio limpa fatos", T.Progress->GetFacts().IsEmpty());
	TestTrue("Reinicio limpa inventario", T.Inventory->GetItems().IsEmpty());
	TestTrue("Reinicio limpa diario", T.Journal->GetDocuments().IsEmpty());
	TestTrue("Item pode ser coletado de novo", T.Inventory->AddItem(Item));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FJamJournalTest, "Jam.Documentos", JamTestFlags)
bool FJamJournalTest::RunTest(const FString&)
{
	FJamTestGame T;
	UDocumentDefinition* Late = NewObject<UDocumentDefinition>(T.Game);
	Late->SortOrder = 2;
	UDocumentDefinition* Early = NewObject<UDocumentDefinition>(T.Game);
	Early->SortOrder = 1;

	T.Journal->OpenDocument(Late);
	T.Journal->OpenDocument(Early);
	T.Journal->OpenDocument(Late);
	const TArray<UDocumentDefinition*> Documents = T.Journal->GetDocuments();
	TestEqual("Reler nao duplica", Documents.Num(), 2);
	TestTrue("Ordenado por SortOrder", Documents.Num() == 2 && Documents[0] == Early);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FJamPuzzleTest, "Jam.Puzzle", JamTestFlags)
bool FJamPuzzleTest::RunTest(const FString&)
{
	FJamTestGame T;
	UItemDefinition* Key = T.MakeItem();
	UItemDefinition* Other = T.MakeItem();

	APuzzleInteractable* Puzzle = T.World->SpawnActorDeferred<APuzzleInteractable>(APuzzleInteractable::StaticClass(), FTransform::Identity);
	Puzzle->RequiredItem = Key;
	Puzzle->SolvedFact = JamTags::Game_SafeOpened;
	Puzzle->Condition.RequiredFacts.AddTag(JamTags::Period_Recovery);
	Puzzle->GrantedFacts.AddTag(JamTags::Period_Devastation);
	Puzzle->FinishSpawning(FTransform::Identity);

	TestFalse("Sem item falha", IJamInteractable::Execute_Interact(Puzzle).bSuccess);
	T.Inventory->AddItem(Key);
	TestFalse("Sem a pista falha", IJamInteractable::Execute_Interact(Puzzle).bSuccess);
	TestTrue("Falha nao consome o item", T.Inventory->HasItem(Key));

	T.Progress->AddFact(JamTags::Period_Recovery);
	T.Inventory->AddItem(Other);
	TestFalse("Item errado selecionado falha", IJamInteractable::Execute_Interact(Puzzle).bSuccess);
	T.Inventory->CycleSelection(1);
	TestTrue("Com tudo, resolve", IJamInteractable::Execute_Interact(Puzzle).bSuccess);
	TestTrue("Concede os fatos", T.Progress->HasFact(JamTags::Period_Devastation));
	TestTrue("Consome o item", T.Inventory->WasUsed(Key));
	TestFalse("Nao resolve duas vezes", IJamInteractable::Execute_Interact(Puzzle).bSuccess);
	TestFalse("Sai da mira depois de resolvido", IJamInteractable::Execute_IsInteractionEnabled(Puzzle));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FJamTimelineTest, "Jam.Epocas", JamTestFlags)
bool FJamTimelineTest::RunTest(const FString&)
{
	FJamTestGame T;
	TestFalse("Epoca bloqueada recusa", T.Timeline->RequestTransition(EJamPeriod::Devastation));
	T.Timeline->UnlockPeriod(EJamPeriod::Devastation);
	TestFalse("Epoca atual recusa", T.Timeline->RequestTransition(EJamPeriod::Cyberpunk));
	TestTrue("Epoca desbloqueada aceita", T.Timeline->RequestTransition(EJamPeriod::Devastation));
	T.Timeline->UnlockPeriod(EJamPeriod::Recovery);
	TestFalse("Pedido durante a transicao e ignorado", T.Timeline->RequestTransition(EJamPeriod::Recovery));
	return true;
}

#endif
