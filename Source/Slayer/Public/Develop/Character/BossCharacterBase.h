// Copyright (c) 2026 Kaito Miyamoto. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "InputMappingContext.h"
#include "Develop/AbilitySystem/BaseAttributeSet.h"
#include "GameFramework/Character.h"
#include "BossCharacterBase.generated.h"

class UBossDataAsset;

/**
 * 
 */
UCLASS()
class SLAYER_API ABossCharacterBase : public ACharacter, public IAbilitySystemInterface
{
public:
	GENERATED_BODY()

public:
	ABossCharacterBase();
	
	// =====関数=====
	/**
	 * ASCを取得
	 * @return AbilitySystemComponent
	 */
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	/**
	 * Bossのパラメータを設定
	 * スポーン直後(FinishingSpwaningの前)にGameModeから呼ぶ
	 * @param InBossData ボスのデータアセット（Attributeの初期値・アビリティ一覧）
	 * @param InLevel レベル
	 */
	void SetBossData(UBossDataAsset* InBossData, int32 InLevel);
protected:
	// =====変数=====
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category = "0_Slayer|Abilities")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY()
	TObjectPtr<UBaseAttributeSet> BaseAttributeSet;
	// SetBossDataで受け取ったボスのデータ
	UPROPERTY(Transient)
	TObjectPtr<UBossDataAsset> BossData;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "0_Slayer|Data")
	int32 CharacterLevel = 1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "0_Slayer|Data")
	TObjectPtr<UInputMappingContext> InputMap;
	
	// Attributeの初期化とアビリティの付与を済ませたか（2回目のPossessで重複させないため）
	bool bInitialized = false;
	// =====関数=====
	virtual void PossessedBy(AController* EventController) override;
	virtual void OnRep_PlayerState() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	void InitAttributes() const;
private:
	// =====関数=====
	void GiveAbilities() const;
	void ConnectActions(UInputComponent* InputComponent) const;
};
