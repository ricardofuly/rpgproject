// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "RAttributeSetBase.h"
#include "RPrimaryAttributes.generated.h"

/**
 * 
 */
UCLASS()
class RPGPROJECT_API URPrimaryAttributes : public URAttributeSetBase
{
	GENERATED_BODY()
public:
	URPrimaryAttributes();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
	
	// Primary Stats
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Vitality, Category = "Primary Attributes")
	FGameplayAttributeData Vitality;
	ATTRIBUTE_ACCESSORS(URPrimaryAttributes, Vitality)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Resistance, Category = "Primary Attributes")
	FGameplayAttributeData Resistance;
	ATTRIBUTE_ACCESSORS(URPrimaryAttributes, Resistance)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Mind, Category = "Primary Attributes")
	FGameplayAttributeData Mind;
	ATTRIBUTE_ACCESSORS(URPrimaryAttributes, Mind)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Strength, Category = "Primary Attributes")
	FGameplayAttributeData Strength;
	ATTRIBUTE_ACCESSORS(URPrimaryAttributes, Strength)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Dexterity, Category = "Primary Attributes")
	FGameplayAttributeData Dexterity;
	ATTRIBUTE_ACCESSORS(URPrimaryAttributes, Dexterity)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Agility, Category = "Primary Attributes")
	FGameplayAttributeData Agility;
	ATTRIBUTE_ACCESSORS(URPrimaryAttributes, Agility)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Intelligence, Category = "Primary Attributes")
	FGameplayAttributeData Intelligence;
	ATTRIBUTE_ACCESSORS(URPrimaryAttributes, Intelligence)
	
	// Progression
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Level, Category = "Primary Attributes")
	FGameplayAttributeData Level;
	ATTRIBUTE_ACCESSORS(URPrimaryAttributes, Level)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_XP, Category = "Primary Attributes")
	FGameplayAttributeData XP;
	ATTRIBUTE_ACCESSORS(URPrimaryAttributes, XP)
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_AttributePoints, Category = "Primary Attributes")
	FGameplayAttributeData AttributePoints;
	ATTRIBUTE_ACCESSORS(URPrimaryAttributes, AttributePoints)
	
protected:
	
	UPROPERTY(BlueprintReadOnly, Category = "Progression")
	int32 MaxLevel = 100;
	
	UPROPERTY(BlueprintReadOnly, Category = "Progression")
	int32 AttributePointsPerLevel = 3;
	
	float GetRequiredXPForLevel(int32 Level) const;
	
	void TryLevelUP(AActor* TargetActor, const FGameplayEffectContextHandle& Context);
	
	UFUNCTION()
	FORCEINLINE void OnRep_Vitality(const FGameplayAttributeData& OldValue) {GAMEPLAYATTRIBUTE_REPNOTIFY(URPrimaryAttributes, Vitality, OldValue);}
	
	UFUNCTION()
	FORCEINLINE void OnRep_Resistance(const FGameplayAttributeData& OldValue) {GAMEPLAYATTRIBUTE_REPNOTIFY(URPrimaryAttributes, Resistance, OldValue);}
	
	UFUNCTION()
	FORCEINLINE void OnRep_Mind(const FGameplayAttributeData& OldValue) {GAMEPLAYATTRIBUTE_REPNOTIFY(URPrimaryAttributes, Mind, OldValue);}
	
	UFUNCTION()
	FORCEINLINE void OnRep_Strength(const FGameplayAttributeData& OldValue) {GAMEPLAYATTRIBUTE_REPNOTIFY(URPrimaryAttributes, Strength, OldValue);}
	
	UFUNCTION()
	FORCEINLINE void OnRep_Dexterity(const FGameplayAttributeData& OldValue) {GAMEPLAYATTRIBUTE_REPNOTIFY(URPrimaryAttributes, Dexterity, OldValue);}
	
	UFUNCTION()
	FORCEINLINE void OnRep_Agility(const FGameplayAttributeData& OldValue) {GAMEPLAYATTRIBUTE_REPNOTIFY(URPrimaryAttributes, Agility, OldValue);}
	
	UFUNCTION()
	FORCEINLINE void OnRep_Intelligence(const FGameplayAttributeData& OldValue) {GAMEPLAYATTRIBUTE_REPNOTIFY(URPrimaryAttributes, Intelligence, OldValue);}
	
	UFUNCTION()
	FORCEINLINE void OnRep_Level(const FGameplayAttributeData& OldValue) {GAMEPLAYATTRIBUTE_REPNOTIFY(URPrimaryAttributes, Level, OldValue);}
	
	UFUNCTION()
	FORCEINLINE void OnRep_XP(const FGameplayAttributeData& OldValue) {GAMEPLAYATTRIBUTE_REPNOTIFY(URPrimaryAttributes, XP, OldValue);}
	
	UFUNCTION()
	FORCEINLINE void OnRep_AttributePoints(const FGameplayAttributeData& OldValue) {GAMEPLAYATTRIBUTE_REPNOTIFY(URPrimaryAttributes, AttributePoints, OldValue);}
	
};
