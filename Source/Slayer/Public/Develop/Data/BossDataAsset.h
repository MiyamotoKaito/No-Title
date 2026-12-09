// Copyright (c) 2026 Kaito Miyamoto. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "BossAttributeInitData.h"
#include "Develop/AbilitySystem/BossAbilityEntry.h"
#include "Develop/Character/BossCharacterBase.h"
#include "Engine/DataAsset.h"
#include "BossDataAsset.generated.h"

/**
 *  ボスのデータをまとめたアセットデータクラス。
 */
UCLASS(BlueprintType)
class SLAYER_API UBossDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly, Category = "0_Slayer|Character") 
	TSoftClassPtr<ABossCharacterBase> BossCharacterBase;
	UPROPERTY(EditDefaultsOnly, Category = "0_Slayer|Stats")
	FBossAttributeInitData BossAttributeInitData;
	UPROPERTY(EditDefaultsOnly, Category = "0_Slayer|Abilities")
	TArray<FBossAbilityEntry> BossAbilityEntries;
	UPROPERTY(EditDefaultsOnly, Category = "0_Slayer|Animation")
	TArray<UAnimMontage*> AnimationMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "0_Slayer|Level")
	TSoftObjectPtr<UWorld> BattleWorld;
};
