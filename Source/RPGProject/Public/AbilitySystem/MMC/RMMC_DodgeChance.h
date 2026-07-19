// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RMMC_Base.h"
#include "RMMC_DodgeChance.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URMMC_DodgeChance : public URMMC_Base
{
	GENERATED_BODY()
public:
	URMMC_DodgeChance();
	
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
	
protected:
	FGameplayEffectAttributeCaptureDefinition AgilityDef;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float BaseValue = 5.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float AgilityCoefficient = 0.4f;
};
