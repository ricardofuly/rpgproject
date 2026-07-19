// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RMMC_Base.h"
#include "RMMC_Attack.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URMMC_Attack : public URMMC_Base
{
	GENERATED_BODY()
public:
	URMMC_Attack();
	
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
	
protected:
	FGameplayEffectAttributeCaptureDefinition StrengthDef;
	FGameplayEffectAttributeCaptureDefinition IntelligenceDef;
	FGameplayEffectAttributeCaptureDefinition DexterityDef;
	FGameplayEffectAttributeCaptureDefinition LevelDef;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float BaseValue = 10.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float PrimaryCoefficient = 1.5f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float DexterityCoefficient = 0.3f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float PerLevelBonus = 1.f;
};
