// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RMMC_Base.h"
#include "RMMC_DamageReduction.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URMMC_DamageReduction : public URMMC_Base
{
	GENERATED_BODY()
public:
	URMMC_DamageReduction();
	
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
	
protected:
	FGameplayEffectAttributeCaptureDefinition ArmourDef;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float DiminishingConstant = 300.f;
};
