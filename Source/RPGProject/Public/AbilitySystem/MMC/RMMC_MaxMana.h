// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RMMC_Base.h"
#include "RMMC_MaxMana.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URMMC_MaxMana : public URMMC_Base
{
	GENERATED_BODY()
public:
	URMMC_MaxMana();
	
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
	
protected:
	FGameplayEffectAttributeCaptureDefinition MindDef;
	FGameplayEffectAttributeCaptureDefinition LevelDef;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float BaseValue = 50.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float MindCoefficient = 10.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float PerLevelBonus = 5.f;	
};
