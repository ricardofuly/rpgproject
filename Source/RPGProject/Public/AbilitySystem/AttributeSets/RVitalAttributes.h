// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "RAttributeSetBase.h"
#include "RVitalAttributes.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URVitalAttributes : public URAttributeSetBase
{
	GENERATED_BODY()
public:
	URVitalAttributes();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
	
	// Attributes
	
	// Health
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Health, Category = "Vital Attributes")
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(URVitalAttributes, Health)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_MaxHealth, Category = "Vital Attributes")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(URVitalAttributes, MaxHealth)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_HealthRegen, Category = "Vital Attributes")
	FGameplayAttributeData HealthRegen;
	ATTRIBUTE_ACCESSORS(URVitalAttributes, HealthRegen)
	
	// Mana
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Mana, Category = "Vital Attributes")
	FGameplayAttributeData Mana;
	ATTRIBUTE_ACCESSORS(URVitalAttributes, Mana)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_MaxMana, Category = "Vital Attributes")
	FGameplayAttributeData MaxMana;
	ATTRIBUTE_ACCESSORS(URVitalAttributes, MaxMana)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_ManaRegen, Category = "Vital Attributes")
	FGameplayAttributeData ManaRegen;
	ATTRIBUTE_ACCESSORS(URVitalAttributes, ManaRegen)
	
	// Stamina
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Stamina, Category = "Vital Attributes")
	FGameplayAttributeData Stamina;
	ATTRIBUTE_ACCESSORS(URVitalAttributes, Stamina)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_MaxStamina, Category = "Vital Attributes")
	FGameplayAttributeData MaxStamina;
	ATTRIBUTE_ACCESSORS(URVitalAttributes, MaxStamina)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_StaminaRegen, Category = "Vital Attributes")
	FGameplayAttributeData StaminaRegen;
	ATTRIBUTE_ACCESSORS(URVitalAttributes, StaminaRegen)
	
	// Meta
	UPROPERTY(BlueprintReadOnly, Category = "Vital Attributes", meta=(HideFromModifiers))
	FGameplayAttributeData Damage;
	ATTRIBUTE_ACCESSORS(URVitalAttributes, Damage)
	
	UPROPERTY(BlueprintReadOnly, Category = "Vital Attributes", meta=(HideFromModifiers))
	FGameplayAttributeData Healing;
	ATTRIBUTE_ACCESSORS(URVitalAttributes, Healing)
	
	UFUNCTION(BlueprintPure, Category = "Vital Attributes")
	bool IsOutOfHealth() const {return bOutOfHealth;}
	
protected:
	
	UFUNCTION()
	FORCEINLINE void OnRep_Health(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URVitalAttributes, Health, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_MaxHealth(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URVitalAttributes, MaxHealth, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_HealthRegen(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URVitalAttributes, HealthRegen, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_Mana(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URVitalAttributes, Mana, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_MaxMana(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URVitalAttributes, MaxMana, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_ManaRegen(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URVitalAttributes, ManaRegen, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_Stamina(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URVitalAttributes, Stamina, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_MaxStamina(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URVitalAttributes, MaxStamina, OldValue); }
	
	UFUNCTION()
	FORCEINLINE void OnRep_StaminaRegen(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(URVitalAttributes, StaminaRegen, OldValue); }
	
private:
	bool bOutOfHealth = false;
	
};
