// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MMC/RMMC_MaxHealth.h"

#include "AbilitySystem/AttributeSets/RPrimaryAttributes.h"

URMMC_MaxHealth::URMMC_MaxHealth()
{
	VitalityDef = MakeTargetCapture(URPrimaryAttributes::GetVitalityAttribute());
	LevelDef = MakeTargetCapture(URPrimaryAttributes::GetLevelAttribute());
	
	RelevantAttributesToCapture.Add(VitalityDef);
	RelevantAttributesToCapture.Add(LevelDef);
}

float URMMC_MaxHealth::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float Vitality = GetCapturedValue(VitalityDef, Spec);
	const float Level = GetCapturedValue(LevelDef, Spec);
	
	return BaseValue + (Vitality * VitalityCoefficient) + FMath::Max(0.f, Level - 1.f) * PerLevelBonus;
}
