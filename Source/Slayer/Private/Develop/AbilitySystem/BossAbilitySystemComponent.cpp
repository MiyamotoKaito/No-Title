// Copyright (c) 2026 Kaito Miyamoto. All rights reserved.


#include "Develop/AbilitySystem/BossAbilitySystemComponent.h"

void UBossAbilitySystemComponent::PressAbilityInput(FGameplayTag InputTag)
{
	if (!CanHandleAbilityInput(InputTag))
	{
		return;
	}

	// ループ中のTryActivateAbilityでアビリティ一覧が変わっても、配列が壊れないようにロックする
	ABILITYLIST_SCOPE_LOCK();
	for (FGameplayAbilitySpec& Spec : GetActivatableAbilities())
	{
		if (!Spec.GetDynamicSpecSourceTags().HasTagExact(InputTag))
		{
			continue;
		}

		// 押しっぱなしの間はTriggeredが毎フレーム届くので、押された最初の1回だけ処理する
		if (Spec.InputPressed)
		{
			continue;
		}

		AbilitySpecInputPressed(Spec);

		if (Spec.IsActive())
		{
			// 実行中のアビリティのWaitInputPressに届けるため、発動時の予測キーでサーバーにも通知する
			const UGameplayAbility* Instance = Spec.GetPrimaryInstance();
			const FPredictionKey PredictionKey = Instance
				? Instance->GetCurrentActivationInfo().GetActivationPredictionKey()
				: FPredictionKey();
			InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputPressed, Spec.Handle, PredictionKey);
		}
		else
		{
			TryActivateAbility(Spec.Handle);
		}
	}
}

void UBossAbilitySystemComponent::ReleaseAbilityInput(FGameplayTag InputTag)
{
	if (!CanHandleAbilityInput(InputTag))
	{
		return;
	}

	ABILITYLIST_SCOPE_LOCK();
	for (FGameplayAbilitySpec& Spec : GetActivatableAbilities())
	{
		if (!Spec.GetDynamicSpecSourceTags().HasTagExact(InputTag))
		{
			continue;
		}

		AbilitySpecInputReleased(Spec);

		if (Spec.IsActive())
		{
			// 溜め技などのWaitInputReleaseに届けるため、サーバーにも離したことを通知する
			const UGameplayAbility* Instance = Spec.GetPrimaryInstance();
			const FPredictionKey PredictionKey = Instance
				? Instance->GetCurrentActivationInfo().GetActivationPredictionKey()
				: FPredictionKey();
			InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputReleased, Spec.Handle, PredictionKey);
		}
	}
}

void UBossAbilitySystemComponent::InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor)
{
	Super::InitAbilityActorInfo(InOwnerActor, InAvatarActor);

	// 乗り移りなどでControllerが変わった時、前の押しっぱなし状態が残ると
	// 次の押下がスキップされて入力が効かなくなるので、押されていない状態に戻す
	ABILITYLIST_SCOPE_LOCK();
	for (FGameplayAbilitySpec& Spec : GetActivatableAbilities())
	{
		Spec.InputPressed = false;
	}
}

bool UBossAbilitySystemComponent::CanHandleAbilityInput(const FGameplayTag& InputTag) const
{
	if (!InputTag.IsValid() || !AbilityActorInfo.IsValid())
	{
		return false;
	}
	return AbilityActorInfo->IsLocallyControlled();
}
