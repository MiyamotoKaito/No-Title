// Copyright (c) 2026 Kaito Miyamoto. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "BattlePhase.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class EBattlePhase : uint8
{
	None,
	Intro,    // 戦闘開始の演出（操作不可）
	Battle,   // ボス戦本体
	BossDown, // 撃破演出（操作不可）
	Crush,    // 塊を砕く
	Capture,  // 獲得演出（砕けた塊からボスが現れる。操作不可）
	Evolution,// 進化演出（レベルが上がって形態が変わった時だけ。操作不可）
	Result    // リザルト
};
