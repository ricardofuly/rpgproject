// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RMMC_Base.h"
#include "RMMC_StaminaRegen.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URMMC_StaminaRegen : public URMMC_Base
{
	GENERATED_BODY()
public:
	URMMC_StaminaRegen();
	
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
	
protected:
	FGameplayEffectAttributeCaptureDefinition MaxStaminaDef;
	FGameplayEffectAttributeCaptureDefinition AgilityDef;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float MaxStaminaPercent = 0.03f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float AgilityCoefficient = 0.1f;
};
