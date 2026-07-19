// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MMC/RMMC_StaminaRegen.h"

#include "AbilitySystem/AttributeSets/RPrimaryAttributes.h"
#include "AbilitySystem/AttributeSets/RVitalAttributes.h"

URMMC_StaminaRegen::URMMC_StaminaRegen()
{
	MaxStaminaDef = MakeTargetCapture(URVitalAttributes::GetMaxStaminaAttribute());
	AgilityDef = MakeTargetCapture(URPrimaryAttributes::GetAgilityAttribute());
	
	RelevantAttributesToCapture.Add(MaxStaminaDef);
	RelevantAttributesToCapture.Add(AgilityDef);
}

float URMMC_StaminaRegen::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float MaxStamina = GetCapturedValue(MaxStaminaDef, Spec);
	const float Agility = GetCapturedValue(AgilityDef, Spec);
	
	return (MaxStamina * MaxStaminaPercent) + (Agility * AgilityCoefficient);
}
