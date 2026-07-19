// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RMMC_Base.h"
#include "RMMC_AttackSpeed.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URMMC_AttackSpeed : public URMMC_Base
{
	GENERATED_BODY()
public:
	URMMC_AttackSpeed();
	
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
	
protected:
	FGameplayEffectAttributeCaptureDefinition DexterityDef;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float BaseValue = 1.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float DexterityCoefficient = 0.005f;
};
