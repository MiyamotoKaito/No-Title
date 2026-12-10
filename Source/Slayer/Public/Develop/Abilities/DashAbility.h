// Copyright (c) 2026 Kaito Miyamoto. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "DashAbility.generated.h"

/**
 * 共通のダッシュアビリティ
 */
UCLASS(Blueprintable)
class SLAYER_API UDashAbility : public UGameplayAbility
{
	GENERATED_BODY()

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "0_Slayer|Dash", meta = (ClampMin = 0.1f))
	float DashDuration;
	UPROPERTY(EditDefaultsOnly, Category = "0_Slayer|Dash", meta = (ClampMin = 0.1f))
	float DashDistance;
	UFUNCTION()
	void OnDashFinished();
};
