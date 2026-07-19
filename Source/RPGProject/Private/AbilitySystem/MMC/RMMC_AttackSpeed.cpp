// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MMC/RMMC_AttackSpeed.h"

#include "AbilitySystem/AttributeSets/RPrimaryAttributes.h"

URMMC_AttackSpeed::URMMC_AttackSpeed()
{
	DexterityDef = MakeTargetCapture(URPrimaryAttributes::GetDexterityAttribute());
	
	RelevantAttributesToCapture.Add(DexterityDef);
}

float URMMC_AttackSpeed::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float Dexterity = GetCapturedValue(DexterityDef, Spec);
	
	return BaseValue + (Dexterity * DexterityCoefficient);
}
