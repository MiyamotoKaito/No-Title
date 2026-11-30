// Copyright (c) 2026 Kaito Miyamoto. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "UObject/Object.h"
#include "BossAbilityEntry.generated.h"

/**
 * アビリティと対応するタグを持つ構造体
 */
USTRUCT(BlueprintType)
struct SLAYER_API FBossAbilityEntry
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "0_Slayer|Abilities")
	TSubclassOf<UGameplayAbility> Ability;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "0_Slayer|Abilities", meta = (Categories = "Input"))
	FGameplayTag Tag;
};
