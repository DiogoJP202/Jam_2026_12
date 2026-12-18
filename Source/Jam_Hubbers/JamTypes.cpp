#include "JamTypes.h"

namespace JamTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Period_Cyberpunk, "Period.Cyberpunk", "Epoca Cyberpunk desbloqueada");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Period_Devastation, "Period.Devastation", "Epoca Devastacao desbloqueada");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Period_Recovery, "Period.Recovery", "Epoca Recuperacao desbloqueada");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Game_SafeOpened, "Game.SafeOpened", "Cofre aberto");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Game_Completed, "Game.Completed", "Jogo concluido");

	FGameplayTag ForPeriod(EJamPeriod Period)
	{
		switch (Period)
		{
		case EJamPeriod::Devastation: return Period_Devastation;
		case EJamPeriod::Recovery: return Period_Recovery;
		default: return Period_Cyberpunk;
		}
	}
}
