// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MMC/RMMC_DamageReduction.h"

#include "AbilitySystem/AttributeSets/RCombatAttributeSet.h"
#include "AbilitySystem/AttributeSets/RPrimaryAttributes.h"

URMMC_DamageReduction::URMMC_DamageReduction()
{
	ArmourDef = MakeTargetCapture(URCombatAttributeSet::GetArmourAttribute());
	
	RelevantAttributesToCapture.Add(ArmourDef);
}

float URMMC_DamageReduction::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float Armour = GetCapturedValue(ArmourDef, Spec);

	if (Armour <- 0.f) return  0.f;
	
	return (Armour / (Armour + DiminishingConstant)) * 100.f;
}
