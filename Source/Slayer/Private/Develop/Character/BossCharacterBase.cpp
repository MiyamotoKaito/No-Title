// Copyright (c) 2026 Kaito Miyamoto. All rights reserved.


#include "Develop/Character/BossCharacterBase.h"
#include "AbilitySystemComponent.h"
#include "AudioMixerBlueprintLibrary.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Develop/Data/BossDataAsset.h"

ABossCharacterBase::ABossCharacterBase()
{
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	AbilitySystemComponent->SetIsReplicated(true);
	
	BaseAttributeSet = CreateDefaultSubobject<UBaseAttributeSet>(TEXT("AttributeSet"));
}

UAbilitySystemComponent* ABossCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent == nullptr ? nullptr : AbilitySystemComponent;
}

void ABossCharacterBase::SetBossData(UBossDataAsset* InBossData, int32 InLevel)
{
	BossData = InBossData;
	CharacterLevel = InLevel;
}

void ABossCharacterBase::PossessedBy(AController* EventController)
{
	Super::PossessedBy(EventController);

	AbilitySystemComponent->InitAbilityActorInfo(this, this);

	// AI→プレイヤーのように続けてPossessされても、初期化は1回だけ
	if (bInitialized)
		return;
	bInitialized = true;

	InitAttributes();
	GiveAbilities();
}

void ABossCharacterBase::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
}

void ABossCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	ConnectActions(PlayerInputComponent);
}

void ABossCharacterBase::InitAttributes() const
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

void ABossCharacterBase::GiveAbilities() const
{
	if (AbilitySystemComponent == nullptr || BossData == nullptr || !HasAuthority())
		return;

	for (auto& E : BossData->BossAbilityEntries)
	{
		if (E.Ability == nullptr)
			continue;
		
		FGameplayAbilitySpec Spec(E.Ability, CharacterLevel);
		
		if (E.Tag.IsValid())
			Spec.GetDynamicSpecSourceTags().AddTag(E.Tag);
		
		AbilitySystemComponent->GiveAbility(Spec);
	}
}

void ABossCharacterBase::ConnectActions(UInputComponent* InputComponent) const
{
	if (!HasAuthority() || !InputMap)
	{
		return;
	}
	
	const APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = 
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>
		(PlayerController()->GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(InputMap, 1);
	}
	
	const UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
}