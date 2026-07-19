// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MMC/RMMC_DodgeChance.h"

#include "AbilitySystem/AttributeSets/RPrimaryAttributes.h"

URMMC_DodgeChance::URMMC_DodgeChance()
{
	AgilityDef = MakeTargetCapture(URPrimaryAttributes::GetAgilityAttribute());
	
	RelevantAttributesToCapture.Add(AgilityDef);
}

float URMMC_DodgeChance::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float Agility = GetCapturedValue(AgilityDef, Spec);
	
	return BaseValue + (Agility * AgilityCoefficient);
}
