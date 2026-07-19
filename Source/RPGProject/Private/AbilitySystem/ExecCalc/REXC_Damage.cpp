// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/ExecCalc/REXC_Damage.h"

#include "AbilitySystem/AttributeSets/RCombatAttributeSet.h"
#include "AbilitySystem/AttributeSets/RVitalAttributes.h"
#include "Misc/RGameplayTags.h"

// namespace RExecDamageStatics
// {
// 	// Source Attributes Def
// 	static FGameplayEffectAttributeCaptureDefinition SourceAttackDef(URCombatAttributeSet::GetAttackAttribute(), EGameplayEffectAttributeCaptureSource::Source, true);
// 	static FGameplayEffectAttributeCaptureDefinition SourceCritDamageDef(URCombatAttributeSet::GetCriticalDamageAttribute(), EGameplayEffectAttributeCaptureSource::Source, true);
// 	static FGameplayEffectAttributeCaptureDefinition SourceCritChanceDef(URCombatAttributeSet::GetCriticalChanceAttribute(), EGameplayEffectAttributeCaptureSource::Source, true);
// 	
// 	// Target Attributes Def
// 	static FGameplayEffectAttributeCaptureDefinition TargetDamageReductionDef(URCombatAttributeSet::GetDamageReductionAttribute(), EGameplayEffectAttributeCaptureSource::Target, false);
// 	static FGameplayEffectAttributeCaptureDefinition TargetDodgeChanceDef(URCombatAttributeSet::GetDodgeChanceAttribute(), EGameplayEffectAttributeCaptureSource::Target, false);
// }

UREXC_Damage::UREXC_Damage()
{
	// using namespace RExecDamageStatics;
	
	SourceAttackDef = FGameplayEffectAttributeCaptureDefinition(URCombatAttributeSet::GetAttackAttribute(), EGameplayEffectAttributeCaptureSource::Source, true);
	SourceCritChanceDef = FGameplayEffectAttributeCaptureDefinition(URCombatAttributeSet::GetCriticalChanceAttribute(), EGameplayEffectAttributeCaptureSource::Source, true);
	SourceCritDamageDef = FGameplayEffectAttributeCaptureDefinition(URCombatAttributeSet::GetCriticalDamageAttribute(), EGameplayEffectAttributeCaptureSource::Source, true);
	TargetDamageReductionDef = FGameplayEffectAttributeCaptureDefinition(URCombatAttributeSet::GetDamageReductionAttribute(), EGameplayEffectAttributeCaptureSource::Target, false);
	TargetDodgeChanceDef = FGameplayEffectAttributeCaptureDefinition(URCombatAttributeSet::GetDodgeChanceAttribute(), EGameplayEffectAttributeCaptureSource::Target, false);
	
	RelevantAttributesToCapture.Add(SourceAttackDef);
	RelevantAttributesToCapture.Add(SourceCritDamageDef);
	RelevantAttributesToCapture.Add(SourceCritChanceDef);
	RelevantAttributesToCapture.Add(TargetDamageReductionDef);
	RelevantAttributesToCapture.Add(TargetDodgeChanceDef);
}

void UREXC_Damage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
	FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	//using namespace RExecDamageStatics;
	
	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();
	
	FAggregatorEvaluateParameters EvalParams;
	EvalParams.SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	EvalParams.TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();
	
	float SourceAttack = 0.f;
	float SourceCriticalChance = 0.f;
	float SourceCriticalDamage = 0.f;
	float TargetDamageReduction = 0.f;
	float TargetDodgeChance = 0.f;
	
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(SourceAttackDef, EvalParams, SourceAttack);
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(SourceCritChanceDef, EvalParams, SourceCriticalChance);
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(SourceCritDamageDef, EvalParams, SourceCriticalDamage);
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(TargetDamageReductionDef, EvalParams, TargetDamageReduction);
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(TargetDodgeChanceDef, EvalParams, TargetDodgeChance);
	
	FGameplayEffectSpec* MutableSpec = ExecutionParams.GetOwningSpecForPreExecuteMod();

	// Dodge
	if (FMath::FRandRange(0.f, 100.f) < TargetDodgeChance)
	{
		MutableSpec->AddDynamicAssetTag(RPG::Data_Damage_Dodged);
		return;
	}
	
	// Critical
	float Damage = FMath::Max(0.f, SourceAttack);

	if (FMath::FRandRange(0.f, 100.f) < SourceCriticalChance)
	{
		const float CritMultiplier = BaseCriticalMultiplier + (SourceCriticalDamage / 100.f);
		Damage *= CritMultiplier;
		MutableSpec->AddDynamicAssetTag(RPG::Data_Damage_Critical);
	}
	
	// Damage Mitigation
	const float MitigationMultiplier = 1.f - (FMath::Clamp(TargetDamageReduction, 0.f, 100.f) / 100.f);
	Damage = FMath::Max(0.f, Damage * MitigationMultiplier);

	if (Damage > 0.f)
	{
		OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(URVitalAttributes::GetDamageAttribute(), EGameplayModOp::Additive, Damage));
	}
}
