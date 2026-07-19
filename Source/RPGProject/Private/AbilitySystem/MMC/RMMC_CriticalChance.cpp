// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MMC/RMMC_CriticalChance.h"

#include "AbilitySystem/AttributeSets/RPrimaryAttributes.h"

URMMC_CriticalChance::URMMC_CriticalChance()
{
	DexterityDef = MakeTargetCapture(URPrimaryAttributes::GetDexterityAttribute());
	IntelligenceDef = MakeTargetCapture(URPrimaryAttributes::GetIntelligenceAttribute());
	
	RelevantAttributesToCapture.Add(DexterityDef);
	RelevantAttributesToCapture.Add(IntelligenceDef);	
}

float URMMC_CriticalChance::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float Dexterity = GetCapturedValue(DexterityDef, Spec);
	const float Intelligence = GetCapturedValue(IntelligenceDef, Spec);
	
	return BaseValue + ((Dexterity + Intelligence) * Coefficient);
}
