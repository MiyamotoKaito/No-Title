// Copyright (c) 2026 Kaito Miyamoto. All rights reserved.


#include "Develop/Abilities/ComboAbility.h"

#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"

UComboAbility::UComboAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
}

void UComboAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	ResetComboState();
	if (!ComboAnimMontage || WindowNames.IsEmpty())
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	UAbilityTask_PlayMontageAndWait* MontageTask = 
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
			this, 
			TEXT("ComboName"),
			ComboAnimMontage,
			1.f,
			WindowNames[0]
			);
	
	MontageTask->OnBlendOut.AddDynamic(this, &UComboAbility::OnMontageFinished);
	MontageTask->OnInterrupted.AddDynamic(this, &UComboAbility::OnMontageCancelled);
	MontageTask->OnCancelled.AddDynamic(this, &UComboAbility::OnMontageCancelled);
	MontageTask->ReadyForActivation();
}

void UComboAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UComboAbility::WaitNextInput()
{
}

void UComboAbility::ResetComboState()
{
}

void UComboAbility::OnHit(FGameplayEventData Payload)
{
}

void UComboAbility::OnWindowBegin(FGameplayEventData Payload)
{
}

void UComboAbility::OnWindowEnd(FGameplayEventData Payload)
{
}

void UComboAbility::OnInputPressed(float WaitTime)
{
}

void UComboAbility::OnMontageFinished()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UComboAbility::OnMontageCancelled()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}
