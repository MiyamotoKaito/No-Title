// Copyright (c) 2026 Kaito Miyamoto. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "BattlePhase.h"
#include "Develop/Data/BossDataAsset.h"
#include "GameFramework/GameMode.h"
#include "BattleGameMode.generated.h"

/**
 * 
 */
UCLASS()
class SLAYER_API ABattleGameMode : public AGameMode
{
	GENERATED_BODY()
public: 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Definition")
	TObjectPtr<UBossDataAsset> BattleDataAsset;
	
	UFUNCTION()
	void SetPhase(EBattlePhase NewPhase);
private:
	UFUNCTION()
	void Intro();
	UFUNCTION()
	void Battle();
	UFUNCTION()
	void BossDown();
	UFUNCTION()
	void Crush();
	UFUNCTION()
	void Capture();
	UFUNCTION()
	void Evolution();
	UFUNCTION()
	void Result();
};
