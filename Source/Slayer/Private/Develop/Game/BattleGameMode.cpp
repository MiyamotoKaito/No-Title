// Copyright (c) 2026 Kaito Miyamoto. All rights reserved.


#include "Develop/Game/BattleGameMode.h"

void ABattleGameMode::SetPhase(EBattlePhase Entry)
{
	switch (Entry)
	{
	case EBattlePhase::Intro:
		Intro();
		break;	
	case EBattlePhase::Battle:
		Battle();
		break;
	case EBattlePhase::BossDown:
		BossDown();
		break;
	case EBattlePhase::Crush:
		Crush();
		break;
	case EBattlePhase::Capture:
		Capture();
		break;
	case EBattlePhase::Evolution:
		Evolution();
		break;
	case EBattlePhase::Result:
		Result();
		break;
	}
}

void ABattleGameMode::Intro()
{
}

void ABattleGameMode::Battle()
{
}

void ABattleGameMode::BossDown()
{
}

void ABattleGameMode::Crush()
{
}

void ABattleGameMode::Capture()
{
}

void ABattleGameMode::Evolution()
{
}

void ABattleGameMode::Result()
{
}
