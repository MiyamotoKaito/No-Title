// Copyright (c) 2026 Kaito Miyamoto. All rights reserved.


#include "Develop/Abilities/DashAbility.h"
#include "Abilities/Tasks/AbilityTask_ApplyRootMotionConstantForce.h"
#include "GameFramework/RootMotionSource.h"

void UDashAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                   const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	AActor* ASCAvatar = GetAvatarActorFromActorInfo();
	if (!ASCAvatar)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	const FVector ForwardVector = ASCAvatar->GetActorForwardVector();
	UAbilityTask_ApplyRootMotionConstantForce* Task = 
		UAbilityTask_ApplyRootMotionConstantForce::ApplyRootMotionConstantForce(
		this, 
		TEXT("Dash"), 
		ForwardVector,
			DashDistance / DashDuration, 
			DashDuration,
			false, 
			nullptr,
			ERootMotionFinishVelocityMode::SetVelocity,
			FVector::ZeroVector, 
			0.f,
			false);
	
	if (!Task)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	Task->OnFinish.AddDynamic(this, &UDashAbility::OnDashFinished);
	Task->ReadyForActivation();
}

void UDashAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(
		Handle, 
		ActorInfo, 
		ActivationInfo, 
		bReplicateEndAbility, 
		bWasCancelled);
}

void UDashAbility::OnDashFinished()
{
	EndAbility(
		CurrentSpecHandle, 
		CurrentActorInfo,
		CurrentActivationInfo, 
		true, 
		false);
}
