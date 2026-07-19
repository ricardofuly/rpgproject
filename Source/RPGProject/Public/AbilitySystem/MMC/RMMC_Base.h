// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "RMMC_Base.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URMMC_Base : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
protected:
	static FGameplayEffectAttributeCaptureDefinition MakeTargetCapture(const FGameplayAttribute& Attribute);
	
	float GetCapturedValue(const FGameplayEffectAttributeCaptureDefinition& Def, const FGameplayEffectSpec& Spec) const;
};
