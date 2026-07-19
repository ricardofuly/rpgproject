// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MMC/RMMC_MaxMana.h"

#include "AbilitySystem/AttributeSets/RPrimaryAttributes.h"

URMMC_MaxMana::URMMC_MaxMana()
{
	MindDef = MakeTargetCapture(URPrimaryAttributes::GetMindAttribute());
	LevelDef = MakeTargetCapture(URPrimaryAttributes::GetLevelAttribute());
	
	RelevantAttributesToCapture.Add(MindDef);
	RelevantAttributesToCapture.Add(LevelDef);
}

float URMMC_MaxMana::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float Mind = GetCapturedValue(MindDef, Spec);
	const float Level = GetCapturedValue(LevelDef, Spec);
	
	return BaseValue + (Mind * MindCoefficient) + FMath::Max(0.f, Level - 1.f) * PerLevelBonus;
}
