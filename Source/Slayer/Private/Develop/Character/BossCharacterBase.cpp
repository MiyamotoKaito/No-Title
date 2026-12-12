// Copyright (c) 2026 Kaito Miyamoto. All rights reserved.


#include "Develop/Character/BossCharacterBase.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "Engine/LocalPlayer.h"
#include "Net/UnrealNetwork.h"
#include "Develop/AbilitySystem/BossAbilitySystemComponent.h"
#include "Develop/Data/BossDataAsset.h"

ABossCharacterBase::ABossCharacterBase()
{
	AbilitySystemComponent = CreateDefaultSubobject<UBossAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	AbilitySystemComponent->SetIsReplicated(true);

	BaseAttributeSet = CreateDefaultSubobject<UBaseAttributeSet>(TEXT("AttributeSet"));
}

UAbilitySystemComponent* ABossCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ABossCharacterBase::SetBossData(UBossDataAsset* InBossData, int32 InLevel)
{
	BossData = InBossData;
	CharacterLevel = InLevel;
}

void ABossCharacterBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// どちらもスポーン時にSetBossDataで決まり、その後は変わらないので最初の1回だけ送る
	DOREPLIFETIME_CONDITION(ABossCharacterBase, BossData, COND_InitialOnly);
	DOREPLIFETIME_CONDITION(ABossCharacterBase, CharacterLevel, COND_InitialOnly);
}

void ABossCharacterBase::BeginPlay()
{
	Super::BeginPlay();

	// Possessの有無に関係なくASCを使える状態にするため、全マシンで一度初期化しておく
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
}

void ABossCharacterBase::PossessedBy(AController* EventController)
{
	Super::PossessedBy(EventController);

	// 操作する側（AI/プレイヤー）が変わったので、ASCが持つController情報を更新する（サーバー）
	AbilitySystemComponent->InitAbilityActorInfo(this, this);

	// AI→プレイヤーのように続けてPossessされても、付与は1回だけ
	// BossDataが無い間は付与済みにしない（後でデータが入った状態でPossessされた時に付与できるように）
	if (bAbilitiesGiven || BossData == nullptr)
	{
		return;
	}

	InitAttributes();
	GiveAbilities();
	bAbilitiesGiven = true;
}

void ABossCharacterBase::OnRep_Controller()
{
	Super::OnRep_Controller();

	// クライアントでもControllerが届いたらASCの情報を更新する
	// （入力の窓口が IsLocallyControlled で判定するので、ここで更新しないと入力が通らない）
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
}

void ABossCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// IMCの追加。SetupPlayerInputComponentは操作しているマシンでだけ呼ばれるので権限の判定は不要
	if (InputMap)
	{
		if (const APlayerController* PlayerController = Cast<APlayerController>(GetController()))
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
				ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
			{
				Subsystem->AddMappingContext(InputMap, 1);
			}
		}
	}

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInputComponent == nullptr || BossData == nullptr)
	{
		return;
	}

	// IAはASCの窓口に直接つなぐ。どのアビリティを動かすかはペイロードのTagでASC側が探す
	for (const FBossAbilityEntry& Entry : BossData->BossAbilityEntries)
	{
		if (Entry.InputAction == nullptr || !Entry.Tag.IsValid())
		{
			continue;
		}

		// Triggeredは押している間毎フレーム届くが、ASC側で押下済みならスキップするので発動は1回
		EnhancedInputComponent->BindAction(Entry.InputAction, ETriggerEvent::Triggered,
			AbilitySystemComponent.Get(), &UBossAbilitySystemComponent::PressAbilityInput, Entry.Tag);
		EnhancedInputComponent->BindAction(Entry.InputAction, ETriggerEvent::Completed,
			AbilitySystemComponent.Get(), &UBossAbilitySystemComponent::ReleaseAbilityInput, Entry.Tag);
	}
}

void ABossCharacterBase::InitAttributes()
{
	auto ASC = GetAbilitySystemComponent();
	if (ASC == nullptr || BossData == nullptr)
	{
		return;
	}
	const FBossAttributeInitData& BossInitData = BossData->BossAttributeInitData;

	// HP
	ASC->SetNumericAttributeBase(UBaseAttributeSet::GetMaxHealthAttribute(),
		BossInitData.Health.GetValueAtLevel(CharacterLevel));
	ASC->SetNumericAttributeBase(UBaseAttributeSet::GetHealthAttribute(),
		ASC->GetNumericAttributeBase(UBaseAttributeSet::GetMaxHealthAttribute()));

	// Power
	ASC->SetNumericAttributeBase(UBaseAttributeSet::GetPowerAttribute(),
		BossInitData.Power.GetValueAtLevel(CharacterLevel));
	ASC->SetNumericAttributeBase(UBaseAttributeSet::GetCriticalChanceAttribute(),
		BossInitData.CriticalChance);
	ASC->SetNumericAttributeBase(UBaseAttributeSet::GetCriticalMultiplierAttribute(),
		BossInitData.CriticalMultiplier);

	// Break
	ASC->SetNumericAttributeBase(UBaseAttributeSet::GetMaxBreakAttribute(),
		BossInitData.Break.GetValueAtLevel(CharacterLevel));
	ASC->SetNumericAttributeBase(UBaseAttributeSet::GetBreakAttribute(),
		ASC->GetNumericAttributeBase(UBaseAttributeSet::GetMaxBreakAttribute()));

	// Defence
	ASC->SetNumericAttributeBase(UBaseAttributeSet::GetDefenseAttribute(),
		BossInitData.Defence.GetValueAtLevel(CharacterLevel));

	// Ultimate
	ASC->SetNumericAttributeBase(UBaseAttributeSet::GetMaxUltimateAttribute(),
		BossInitData.Ultimate.GetValueAtLevel(CharacterLevel));
	ASC->SetNumericAttributeBase(UBaseAttributeSet::GetUltimateAttribute(),
		0.0f);
}

void ABossCharacterBase::GiveAbilities()
{
	if (AbilitySystemComponent == nullptr || BossData == nullptr || !HasAuthority())
	{
		return;
	}

	for (const auto& Entry : BossData->BossAbilityEntries)
	{
		if (Entry.Ability == nullptr)
		{
			continue;
		}

		FGameplayAbilitySpec Spec(Entry.Ability, CharacterLevel);

		// 入力との紐づけはSpecの動的タグで持つ（同じGAでもボスごとに別の入力へ割り当てられるように）
		if (Entry.Tag.IsValid())
		{
			Spec.GetDynamicSpecSourceTags().AddTag(Entry.Tag);
		}

		AbilitySystemComponent->GiveAbility(Spec);
	}
}
