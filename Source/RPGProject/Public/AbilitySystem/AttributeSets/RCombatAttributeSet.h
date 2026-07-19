// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "RAttributeSetBase.h"
#include "RCombatAttributeSet.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URCombatAttributeSet : public URAttributeSetBase
{
	GENERATED_BODY()
public:
	URCombatAttributeSet();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	
	// Attributes
	
	// Attack
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Attack, Category = "Combat Attributes")
	FGameplayAttributeData Attack;
	ATTRIBUTE_ACCESSORS(URCombatAttributeSet, Attack)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_AttackSpeed, Category = "Combat Attributes")
	FGameplayAttributeData AttackSpeed;
	ATTRIBUTE_ACCESSORS(URCombatAttributeSet, AttackSpeed)
	
	// Critical
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_CriticalChance, Category = "Combat Attributes")
	FGameplayAttributeData CriticalChance;
	ATTRIBUTE_ACCESSORS(URCombatAttributeSet, CriticalChance)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_CriticalDamage, Category = "Combat Attributes")
	FGameplayAttributeData CriticalDamage;
	ATTRIBUTE_ACCESSORS(URCombatAttributeSet, CriticalDamage)
	
	// Defence
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Armour, Category = "Combat Attributes")
	FGameplayAttributeData Armour;
	ATTRIBUTE_ACCESSORS(URCombatAttributeSet, Armour)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_DodgeChance, Category = "Combat Attributes")
	FGameplayAttributeData DodgeChance;
	ATTRIBUTE_ACCESSORS(URCombatAttributeSet, DodgeChance)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_DamageReduction, Category = "Combat Attributes")
	FGameplayAttributeData DamageReduction;
	ATTRIBUTE_ACCESSORS(URCombatAttributeSet, DamageReduction)
	
	// Mobility
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_MoveSpeed, Category = "Combat Attributes")
	FGameplayAttributeData MoveSpeed;
	ATTRIBUTE_ACCESSORS(URCombatAttributeSet, MoveSpeed)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_DashCooldownReduction, Category = "Combat Attributes")
	FGameplayAttributeData DashCooldownReduction;
	ATTRIBUTE_ACCESSORS(URCombatAttributeSet, DashCooldownReduction)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_DashDistance, Category = "Combat Attributes")
	FGameplayAttributeData DashDistance;
	ATTRIBUTE_ACCESSORS(URCombatAttributeSet, DashDistance)
	
protected:
	
	UFUNCTION()
	FORCEINLINE void OnRep_Attack(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URCombatAttributeSet, Attack, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_AttackSpeed(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URCombatAttributeSet, AttackSpeed, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_CriticalChance(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URCombatAttributeSet, CriticalChance, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_CriticalDamage(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URCombatAttributeSet, CriticalDamage, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_Armour(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URCombatAttributeSet, Armour, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_DodgeChance(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URCombatAttributeSet, DodgeChance, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_DamageReduction(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URCombatAttributeSet, DamageReduction, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_MoveSpeed(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URCombatAttributeSet, MoveSpeed, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_DashCooldownReduction(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URCombatAttributeSet, DashCooldownReduction, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_DashDistance(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URCombatAttributeSet, DashDistance, OldValue); }
};
