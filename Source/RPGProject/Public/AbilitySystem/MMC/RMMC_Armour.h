// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RMMC_Base.h"
#include "RMMC_Armour.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URMMC_Armour : public URMMC_Base
{
	GENERATED_BODY()
public:
	URMMC_Armour();
	
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
	
protected:
	FGameplayEffectAttributeCaptureDefinition ResistanceDef;
	FGameplayEffectAttributeCaptureDefinition LevelDef;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float BaseValue = 5.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float ResistanceCoefficient = 2.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float PerLevelBonus = 1.f; 
};
