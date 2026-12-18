#pragma once

#include "Components/ActorComponent.h"
#include "CoreMinimal.h"
#include "InputCoreTypes.h"
#include "JamSmokeTest.generated.h"

class AJamPlayerController;

/**
 * Joga a vertical slice sozinho, inclusive na build empacotada: <jogo>.exe -JamSmoke
 * Encontra os objetos pela Actor Tag, mira neles e aperta as teclas reais (Enhanced Input). O resultado sai no log
 * ("JAMSMOKE RESULT") e no codigo de saida. So existe fora de Shipping.
 */
UCLASS()
class UJamSmokeTest : public UActorComponent
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

private:
	void Advance();
	void Finish(bool bPassed, const FString& Reason);

	/** Vira a camera para o ator com a tag; com bTeleport, antes coloca o jogador diante dele. */
	bool AimAt(FName ActorTag, bool bTeleport) const;
	void PressKey(const FKey& Key);
	void ReleaseKey();
	void Screenshot(const TCHAR* Name) const;
	AJamPlayerController* GetPlayer() const;

	int32 Step = 0;
	int32 AimTicks = 0;
	int32 KeyCheck = 0;
	FVector KeyCheckLocation = FVector::ZeroVector;
	FKey HeldKey;
	double StepStartTime = 0.0;
	FTimerHandle Timer;
};
