// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "REXC_Damage.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API UREXC_Damage : public UGameplayEffectExecutionCalculation
{
	GENERATED_BODY()
public:
	UREXC_Damage();
	
	virtual void Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override;
	
protected:
	UPROPERTY(EditDefaultsOnly, Category="Formula")
	float BaseCriticalMultiplier = 1.5f;
	
	FGameplayEffectAttributeCaptureDefinition SourceAttackDef;
	FGameplayEffectAttributeCaptureDefinition SourceCritChanceDef;
	FGameplayEffectAttributeCaptureDefinition SourceCritDamageDef;
	FGameplayEffectAttributeCaptureDefinition TargetDamageReductionDef;
	FGameplayEffectAttributeCaptureDefinition TargetDodgeChanceDef;
};
