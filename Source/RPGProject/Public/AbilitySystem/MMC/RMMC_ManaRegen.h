// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RMMC_Base.h"
#include "RMMC_ManaRegen.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URMMC_ManaRegen : public URMMC_Base
{
	GENERATED_BODY()
public:
	URMMC_ManaRegen();
	
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
	
protected:
	FGameplayEffectAttributeCaptureDefinition MaxManaDef;
	FGameplayEffectAttributeCaptureDefinition MindDef;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float MaxManaPercent = 0.03f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float MindCoefficient = 0.1f;
};
