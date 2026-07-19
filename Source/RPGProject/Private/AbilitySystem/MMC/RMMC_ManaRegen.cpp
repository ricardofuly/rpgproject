// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MMC/RMMC_ManaRegen.h"

#include "AbilitySystem/AttributeSets/RPrimaryAttributes.h"
#include "AbilitySystem/AttributeSets/RVitalAttributes.h"

URMMC_ManaRegen::URMMC_ManaRegen()
{
	MaxManaDef = MakeTargetCapture(URVitalAttributes::GetMaxManaAttribute());
	MindDef = MakeTargetCapture(URPrimaryAttributes::GetMindAttribute());
	
	RelevantAttributesToCapture.Add(MaxManaDef);
	RelevantAttributesToCapture.Add(MindDef);
}

float URMMC_ManaRegen::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float MaxMana = GetCapturedValue(MaxManaDef, Spec);
	const float Mind = GetCapturedValue(MindDef, Spec);
	
	return (MaxMana * MaxManaPercent) + (Mind * MindCoefficient);
}
