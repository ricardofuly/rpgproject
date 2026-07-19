// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RMMC_Base.h"
#include "RMMC_MoveSpeed.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URMMC_MoveSpeed : public URMMC_Base
{
	GENERATED_BODY()
public:
	URMMC_MoveSpeed();
	
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
	
protected:
	FGameplayEffectAttributeCaptureDefinition AgilityDef;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float BaseValue = 600.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float AgilityCoefficient = 2.f;
};
