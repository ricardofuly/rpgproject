// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RMMC_Base.h"
#include "RMMC_CriticalChance.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URMMC_CriticalChance : public URMMC_Base
{
	GENERATED_BODY()
public:
	URMMC_CriticalChance();
	
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
	
protected:
	FGameplayEffectAttributeCaptureDefinition DexterityDef;
	FGameplayEffectAttributeCaptureDefinition IntelligenceDef;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float BaseValue = 5.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float Coefficient = 0.3f;
};
