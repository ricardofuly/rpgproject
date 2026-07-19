// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RMMC_Base.h"
#include "RMMC_MaxHealth.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URMMC_MaxHealth : public URMMC_Base
{
	GENERATED_BODY()
public:
	URMMC_MaxHealth();
	
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
	
protected:
	FGameplayEffectAttributeCaptureDefinition VitalityDef;
	FGameplayEffectAttributeCaptureDefinition LevelDef;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float BaseValue = 100.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float VitalityCoefficient = 10.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float PerLevelBonus = 5.f;	
};
