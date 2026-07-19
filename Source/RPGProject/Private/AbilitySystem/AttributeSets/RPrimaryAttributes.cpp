// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AttributeSets/RPrimaryAttributes.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayEffectExtension.h"
#include "Misc/RGameplayTags.h"
#include "Net/UnrealNetwork.h"

URPrimaryAttributes::URPrimaryAttributes()
	: Vitality(1.f),
	  Resistance(1.f),
	  Mind(1.f),
	  Strength(1.f),
	  Dexterity(1.f),
	  Agility(1.f),
	  Intelligence(1.f),
	  Level(1.f),
	  XP(0.f),
      AttributePoints(0.f)
{
}

void URPrimaryAttributes::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME_CONDITION_NOTIFY(URPrimaryAttributes, Vitality, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPrimaryAttributes, Resistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPrimaryAttributes, Mind, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPrimaryAttributes, Strength, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPrimaryAttributes, Dexterity, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPrimaryAttributes, Agility, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPrimaryAttributes, Intelligence, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPrimaryAttributes, Level, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPrimaryAttributes, XP, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URPrimaryAttributes, AttributePoints, COND_None, REPNOTIFY_Always);
}

void URPrimaryAttributes::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (   Attribute == GetVitalityAttribute() 
		|| Attribute == GetResistanceAttribute() 
		|| Attribute == GetMindAttribute() 
		|| Attribute == GetStrengthAttribute() 
		|| Attribute == GetDexterityAttribute() 
		|| Attribute == GetAgilityAttribute() 
		|| Attribute == GetIntelligenceAttribute() 
		)
	{
		ClampAttribute(NewValue, 1.f, 9999.f);
	}
	else if (Attribute == GetLevelAttribute())
	{
		ClampAttribute(NewValue, 1.f, static_cast<float>(MaxLevel));
	}
	else if (Attribute == GetXPAttribute())
	{
		ClampAttribute(NewValue, 0.f, TNumericLimits<float>::Max());
	}
	else if (Attribute == GetAttributePointsAttribute())
	{
		ClampAttribute(NewValue, 0.f, TNumericLimits<float>::Max());
	}
}

void URPrimaryAttributes::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	if (Data.EvaluatedData.Attribute == GetXPAttribute())
	{
		AActor* TargetActor = Data.Target.GetAvatarActor();

		if (TargetActor && TargetActor->HasAuthority())
		{
			TryLevelUP(TargetActor, Data.EffectSpec.GetEffectContext());
		}
	}
}

float URPrimaryAttributes::GetRequiredXPForLevel(int32 InLevel) const
{
	//@TODO: Implement a more complex XP curve if needed
	return 100.f * FMath::Pow(InLevel, 1.5);
}

void URPrimaryAttributes::TryLevelUP(AActor* TargetActor, const FGameplayEffectContextHandle& Context)
{
	int32 LevelsGained = 0;

	while (GetLevel() < MaxLevel && GetXP() >= GetRequiredXPForLevel(FMath::TruncToInt(GetLevel())))
	{
		const float RequiredXP = GetRequiredXPForLevel(FMath::TruncToInt(GetLevel()));
		SetXP(GetXP() - RequiredXP);
		SetLevel(GetLevel() + 1);
		SetAttributePoints(GetAttributePoints() + AttributePointsPerLevel);
		++LevelsGained;
	}

	if (GetLevel() >= MaxLevel)
	{
		SetXP(0.f);
	}

	if (LevelsGained > 0)
	{
		FGameplayEventData EventData;
		EventData.EventTag = RPG::Event_LevelUp;
		EventData.Target = TargetActor;
		EventData.EventMagnitude = GetLevel();
		
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(TargetActor, RPG::Event_LevelUp, EventData);
	}
}
