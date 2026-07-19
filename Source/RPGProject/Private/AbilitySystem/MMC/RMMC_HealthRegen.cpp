// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MMC/RMMC_HealthRegen.h"

#include "AbilitySystem/AttributeSets/RPrimaryAttributes.h"
#include "AbilitySystem/AttributeSets/RVitalAttributes.h"

URMMC_HealthRegen::URMMC_HealthRegen()
{
	VitalityDef = MakeTargetCapture(URPrimaryAttributes::GetVitalityAttribute());
	MaxHealthDef = MakeTargetCapture(URVitalAttributes::GetMaxHealthAttribute());
	
	RelevantAttributesToCapture.Add(VitalityDef);
	RelevantAttributesToCapture.Add(MaxHealthDef);
}

float URMMC_HealthRegen::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float MaxHealth = GetCapturedValue(MaxHealthDef, Spec);
	const float Vitality = GetCapturedValue(VitalityDef, Spec);
	
	return (MaxHealth * MaxHealthPercent) + (Vitality * VitalityCoefficient);
}
