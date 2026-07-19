// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RMMC_Base.h"
#include "RMMC_MaxStamina.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URMMC_MaxStamina : public URMMC_Base
{
	GENERATED_BODY()
public:
	URMMC_MaxStamina();
	
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
	
protected:
	FGameplayEffectAttributeCaptureDefinition AgilityDef;
	FGameplayEffectAttributeCaptureDefinition StrengthDef;
	FGameplayEffectAttributeCaptureDefinition LevelDef;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float BaseValue = 100.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float AgilityCoefficient = 8.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float StrengthCoefficient = 2.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float PerLevelBonus = 5.f;	
};
