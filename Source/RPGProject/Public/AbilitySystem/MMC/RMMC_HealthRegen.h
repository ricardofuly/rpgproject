// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RMMC_Base.h"
#include "RMMC_HealthRegen.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URMMC_HealthRegen : public URMMC_Base
{
	GENERATED_BODY()
public:
	URMMC_HealthRegen();
	
	virtual  float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
	
protected:
	FGameplayEffectAttributeCaptureDefinition MaxHealthDef;
	FGameplayEffectAttributeCaptureDefinition VitalityDef;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float MaxHealthPercent = 0.02f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float VitalityCoefficient = 0.1f;
	
};
