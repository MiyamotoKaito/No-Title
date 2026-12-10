// Copyright (c) 2026 Kaito Miyamoto. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "ComboAbility.generated.h"

/**
 * 
 */
UCLASS()
class SLAYER_API UComboAbility : public UGameplayAbility
{
	GENERATED_BODY()
	
public: 
	UComboAbility();
protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
private:
	void WaitNextInput();
	void ResetComboState();
	
	UPROPERTY(EditDefaultsOnly, Category= "0_Slayer|Combo", meta=(AllowPrivateAccess=true))
	TArray<FName> WindowNames = {FName("Attack1"), FName("Attack2"), FName("Attack3")};
	
	UPROPERTY(EditDefaultsOnly, Category = "0_Slayer|Combo")
	TObjectPtr<UAnimMontage> ComboAnimMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "0_Slayer|Combo")
	FGameplayTag WindowBeginTag;
	
	UPROPERTY(EditDefaultsOnly, Category = "0_Slayer|Combo")
	FGameplayTag WindowEndTag;
	
	UPROPERTY(EditDefaultsOnly, Category = "0_Slayer|Combo")
	FGameplayTag HitTag;
	
	int32 ComboIndex = 0;
	bool bIsComboWindowOpen = false;
	bool bIsComboWindowQueueActive = false;
	
	UFUNCTION()
	void OnMontageEnded();
	UFUNCTION()
	void OnHit(FGameplayEventData Payload);
	UFUNCTION()
	void OnWindowBegin(FGameplayEventData Payload);
	UFUNCTION()
	void OnWindowEnd(FGameplayEventData Payload);
	UFUNCTION()
	void OnInputPressed(float WaitTime);
	UFUNCTION()
	void OnMontageFinished();
	UFUNCTION()
	void OnMontageCancelled();
};
