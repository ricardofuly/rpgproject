// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MMC/RMMC_Armour.h"

#include "AbilitySystem/AttributeSets/RPrimaryAttributes.h"

URMMC_Armour::URMMC_Armour()
{
	ResistanceDef = MakeTargetCapture(URPrimaryAttributes::GetResistanceAttribute());
	LevelDef = MakeTargetCapture(URPrimaryAttributes::GetLevelAttribute());
	
	RelevantAttributesToCapture.Add(ResistanceDef);
	RelevantAttributesToCapture.Add(LevelDef);
}

float URMMC_Armour::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float Resistance = GetCapturedValue(ResistanceDef, Spec);
	const float Level = GetCapturedValue(LevelDef, Spec);
	
	return BaseValue + (Resistance * ResistanceCoefficient) + FMath::Max(0.f, Level -1.f) * PerLevelBonus;
}
