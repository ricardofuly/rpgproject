// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MMC/RMMC_Base.h"

FGameplayEffectAttributeCaptureDefinition URMMC_Base::MakeTargetCapture(const FGameplayAttribute& Attribute)
{
	return FGameplayEffectAttributeCaptureDefinition(Attribute, EGameplayEffectAttributeCaptureSource::Target, false);
}

float URMMC_Base::GetCapturedValue(const FGameplayEffectAttributeCaptureDefinition& Def,
	const FGameplayEffectSpec& Spec) const
{
	FAggregatorEvaluateParameters EvalParams;
	EvalParams.SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	EvalParams.TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();
	
	float Value = 0.f;
	GetCapturedAttributeMagnitude(Def, Spec, EvalParams, Value);
	return Value;
}
