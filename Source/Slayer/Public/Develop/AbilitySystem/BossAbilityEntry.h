// Copyright (c) 2026 Kaito Miyamoto. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "InputAction.h"
#include "Abilities/GameplayAbility.h"
#include "UObject/Object.h"
#include "BossAbilityEntry.generated.h"

/**
 * アビリティと対応するタグ,InputActionを持つ構造体
 */
USTRUCT(BlueprintType)
struct SLAYER_API FBossAbilityEntry
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "0_Slayer|Abilities")
	TSubclassOf<UGameplayAbility> Ability;
	
	// 入力とアビリティを紐づけるInputTag。付与時にSpecの動的タグに入る
	// （保存済みのDataAssetの設定が消えないよう、変数名はTagのまま）
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "0_Slayer|Abilities", meta = (Categories = "Input"))
	FGameplayTag Tag;

	// プレイヤー操作時のみ使用。AIはInputTagで直接発動するので無視する
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "0_Slayer|Input")
	TObjectPtr<UInputAction> InputAction;
};
