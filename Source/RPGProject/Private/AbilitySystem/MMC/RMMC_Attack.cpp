// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MMC/RMMC_Attack.h"

#include "AbilitySystem/AttributeSets/RPrimaryAttributes.h"

URMMC_Attack::URMMC_Attack()
{
	StrengthDef = MakeTargetCapture(URPrimaryAttributes::GetStrengthAttribute());
	IntelligenceDef = MakeTargetCapture(URPrimaryAttributes::GetIntelligenceAttribute());
	DexterityDef = MakeTargetCapture(URPrimaryAttributes::GetDexterityAttribute());
	LevelDef = MakeTargetCapture(URPrimaryAttributes::GetLevelAttribute());
	
	RelevantAttributesToCapture.Add(StrengthDef);
	RelevantAttributesToCapture.Add(IntelligenceDef);
	RelevantAttributesToCapture.Add(DexterityDef);
	RelevantAttributesToCapture.Add(LevelDef);	
}

float URMMC_Attack::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float Strength = GetCapturedValue(StrengthDef, Spec);
	const float Intelligence = GetCapturedValue(IntelligenceDef, Spec);
	const float Dexterity = GetCapturedValue(DexterityDef, Spec);
	const float Level = GetCapturedValue(LevelDef, Spec);
	
	const float PrimaryDamageStat = FMath::Max(Strength, Intelligence);
	
	return BaseValue + (PrimaryDamageStat * PrimaryCoefficient) + (Dexterity * DexterityCoefficient) + FMath::Max(0.f, Level -1.f);
}
