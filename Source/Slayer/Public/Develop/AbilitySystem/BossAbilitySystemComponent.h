// Copyright (c) 2026 Kaito Miyamoto. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "BossAbilitySystemComponent.generated.h"

/**
 * アビリティ入力の窓口を持つASC。
 * プレイヤーのInputActionも、将来のAI（BTタスクなど）も、PressAbilityInput / ReleaseAbilityInput だけを呼ぶ。
 * 入力とアビリティの紐づけは、付与時にSpecの動的タグへ入れたInputTagで行う。
 */
UCLASS()
class SLAYER_API UBossAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	/**
	 * InputTagに紐づくアビリティの入力が押された
	 * BindActionのペイロードで渡すので値渡し
	 * @param InputTag 押された入力のタグ
	 */
	void PressAbilityInput(FGameplayTag InputTag);

	/**
	 * InputTagに紐づくアビリティの入力が離された
	 * @param InputTag 離された入力のタグ
	 */
	void ReleaseAbilityInput(FGameplayTag InputTag);

	virtual void InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor) override;

private:
	/**
	 * このマシンで入力を処理してよいか
	 * 操作している側（プレイヤーなら自分のクライアント、AIならサーバー）だけが処理し、
	 * サーバーへの同期はASCの仕組み（LocalPredicted、InvokeReplicatedEvent）に任せる
	 */
	bool CanHandleAbilityInput(const FGameplayTag& InputTag) const;
};
