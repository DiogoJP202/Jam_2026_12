#pragma once

#include "Components/ActorComponent.h"
#include "CoreMinimal.h"
#include "JamSmokeTest.generated.h"

class AJamPlayerController;

/**
 * Joga a vertical slice sozinho, inclusive na build empacotada: <jogo>.exe -JamSmoke
 * Encontra os objetos pela Actor Tag, mira neles e usa a interacao real. O resultado sai no log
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

	/** Coloca o jogador diante do ator com a tag, olhando para ele. */
	bool AimAt(FName ActorTag) const;
	void Screenshot(const TCHAR* Name) const;
	AJamPlayerController* GetPlayer() const;

	int32 Step = 0;
	bool bAimed = false;
	double StepStartTime = 0.0;
	FTimerHandle Timer;
};
