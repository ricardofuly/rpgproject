// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MMC/RMMC_MoveSpeed.h"

#include "AbilitySystem/AttributeSets/RPrimaryAttributes.h"

URMMC_MoveSpeed::URMMC_MoveSpeed()
{
	AgilityDef = MakeTargetCapture(URPrimaryAttributes::GetAgilityAttribute());
	
	RelevantAttributesToCapture.Add(AgilityDef);
}

float URMMC_MoveSpeed::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float Agility = GetCapturedValue(AgilityDef, Spec);
	
	return BaseValue + (Agility * AgilityCoefficient);
}
