// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AttributeSets/RAttributeSetBase.h"

#include "AbilitySystemComponent.h"

void URAttributeSetBase::ClampAttribute(float& NewValue, float Min, float Max)
{
	NewValue = FMath::Clamp(NewValue, Min, Max);
}

void URAttributeSetBase::AdjustAttributeForMaxChange(FGameplayAttributeData& AffectedAttribute,
	const FGameplayAttributeData& MaxAttribute, float NewMaxValue,
	const FGameplayAttribute& AffectedAttributeProperty) const
{
	UAbilitySystemComponent* AbilityComp = GetOwningAbilitySystemComponent();
	if (!AbilityComp) return;
	
	const float CurrentMaxValue = MaxAttribute.GetCurrentValue();
	
	if (!FMath::IsNearlyEqual(CurrentMaxValue, NewMaxValue) && AbilityComp)
	{
		const float CurrentValue = AffectedAttribute.GetCurrentValue();
		float NewDelta = (CurrentMaxValue > 0.f) ? (CurrentValue * NewMaxValue / CurrentMaxValue) - CurrentValue : NewMaxValue;
		
		AbilityComp->ApplyModToAttributeUnsafe(AffectedAttributeProperty, EGameplayModOp::Additive, NewDelta);
	}
}
