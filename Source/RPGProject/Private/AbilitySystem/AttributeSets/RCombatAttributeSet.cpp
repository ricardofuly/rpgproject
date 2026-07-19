// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AttributeSets/RCombatAttributeSet.h"

#include "Net/UnrealNetwork.h"

URCombatAttributeSet::URCombatAttributeSet()
	: Attack(0.f),
	  AttackSpeed(0.f),
	  CriticalChance(0.f),
	  CriticalDamage(0.f),
	  Armour(0.f),
	  DodgeChance(0.f),
	  DamageReduction(0.f),
	  MoveSpeed(0.f),
	  DashCooldownReduction(1.f),
	  DashDistance(600.f)
{
}

void URCombatAttributeSet::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME_CONDITION_NOTIFY(URCombatAttributeSet, Attack, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URCombatAttributeSet, AttackSpeed, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URCombatAttributeSet, CriticalChance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URCombatAttributeSet, CriticalDamage, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URCombatAttributeSet, Armour, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URCombatAttributeSet, DodgeChance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URCombatAttributeSet, DamageReduction, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URCombatAttributeSet, MoveSpeed, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URCombatAttributeSet, DashCooldownReduction, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URCombatAttributeSet, DashDistance, COND_None, REPNOTIFY_Always);
}

void URCombatAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
	
	if (Attribute == GetAttackSpeedAttribute())
	{
		ClampAttribute(NewValue, 0.1f, 5.f);
	}
	else if (Attribute == GetCriticalChanceAttribute())
	{
		ClampAttribute(NewValue, 0.f, 100.f);
	}
	else if (Attribute == GetCriticalDamageAttribute())
	{
		ClampAttribute(NewValue, 0.f, 1000.f);
	}
	else if (Attribute == GetDodgeChanceAttribute())
	{
		ClampAttribute(NewValue, 0.f, 100.f);
	}
	else if (Attribute == GetDamageReductionAttribute())
	{
		ClampAttribute(NewValue, 0.f, 100.f);
	}
	else if (Attribute == GetMoveSpeedAttribute())
	{
		ClampAttribute(NewValue, 0.f, 2000.f);
	}
	else if (Attribute == GetDashCooldownReductionAttribute())
	{
		ClampAttribute(NewValue, 0.f, 100.f);
	}
	else if (Attribute == GetDashDistanceAttribute())
	{
		ClampAttribute(NewValue, 0.f, 5000.f);
	}
}
