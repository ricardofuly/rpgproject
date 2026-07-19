// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MMC/RMMC_MaxStamina.h"

#include "AbilitySystem/AttributeSets/RPrimaryAttributes.h"

URMMC_MaxStamina::URMMC_MaxStamina()
{
	AgilityDef = MakeTargetCapture(URPrimaryAttributes::GetAgilityAttribute());
	StrengthDef = MakeTargetCapture(URPrimaryAttributes::GetStrengthAttribute());
	LevelDef = MakeTargetCapture(URPrimaryAttributes::GetLevelAttribute());
	
	RelevantAttributesToCapture.Add(AgilityDef);
	RelevantAttributesToCapture.Add(StrengthDef);
	RelevantAttributesToCapture.Add(LevelDef);
}

float URMMC_MaxStamina::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float Agility = GetCapturedValue(AgilityDef, Spec);
	const float Strength = GetCapturedValue(StrengthDef, Spec);
	const float Level = GetCapturedValue(LevelDef, Spec);
	
	return BaseValue + (Agility * AgilityCoefficient) + (Strength * StrengthCoefficient) + FMath::Max(0.f, Level - 1.f) * PerLevelBonus;
}
