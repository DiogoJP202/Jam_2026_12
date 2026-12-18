#pragma once

#include "Components/ActorComponent.h"
#include "Containers/Ticker.h"
#include "CoreMinimal.h"
#include "InputCoreTypes.h"
#include "JamSmokeTest.generated.h"

class AJamPlayerController;

/**
 * Joga a vertical slice sozinho, inclusive na build empacotada: <jogo>.exe -JamSmoke
 * Encontra os objetos pela Actor Tag, mira neles e aperta as teclas reais (Enhanced Input). O resultado sai no log
 * ("JAMSMOKE RESULT"). O PASS so aparece se o botao Sair do menu encerrar o jogo. So existe fora de Shipping.
 */
UCLASS()
class UJamSmokeTest : public UActorComponent
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
	void Advance();
	/** Responde as telas de escolha de epoca e de senha. Retorna true se havia uma aberta. */
	bool AnswerScreen();
	/** Percorre o roteiro de menus da passagem atual. Retorna false quando ele termina. */
	bool AdvanceMenus();
	void Fail(const FString& Reason);

	/** Vira a camera para o ator com a tag; com bTeleport, antes coloca o jogador diante dele. */
	/** Mira no ator. Distance > 0: antes, coloca o jogador a essa distancia do centro dele. */
	bool AimAt(FName ActorTag, float Distance) const;
	/** Altura da camera em relacao aos pes. */
	float GetEyeHeight() const;
	/** Posicao da camera em relacao ao centro do corpo. */
	FVector GetEyeOffset() const;
	void PressKey(const FKey& Key);
	void ReleaseKey();
	/** Tecla pela interface (Slate), como a do teclado de verdade: chega primeiro ao menu em foco. */
	void TypeKey(const FKey& Key);
	void Screenshot(const TCHAR* Name) const;
	AJamPlayerController* GetPlayer() const;

	int32 Step = 0;
	float StandingEyeHeight = 0.f;
	int32 ReachCheck = 0;
	int32 MenuStep = 0;
	int32 AimTicks = 0;
	int32 KeyCheck = 0;
	FVector KeyCheckLocation = FVector::ZeroVector;
	FKey HeldKey;
	FKey TypedKey;
	/** Digitadas uma por passo. */
	TArray<FKey> PendingKeys;
	int32 CodeTries = 0;
	double StepStartTime = 0.0;
	/** Relogio proprio: os timers do mundo param na pausa. */
	FTSTicker::FDelegateHandle Ticker;
};
