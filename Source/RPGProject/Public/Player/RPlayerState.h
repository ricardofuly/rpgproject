// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/RAbilitySystem.h"
#include "GameFramework/PlayerState.h"
#include "RPlayerState.generated.h"

class URPrimaryAttributes;
class URCombatAttributeSet;
class URVitalAttributes;
/**
 * 
 */
UCLASS()
class RPGPROJECT_API ARPlayerState : public APlayerState
{
	GENERATED_BODY()
public:
	ARPlayerState();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	TObjectPtr<URAbilitySystem> AbilitySystemComponent;
	
	void InitActorInfo(APlayerState* PlayerState, APawn* Pawn);
	
protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	EGameplayEffectReplicationMode ReplicationMode = EGameplayEffectReplicationMode::Mixed;
	
private:
	
	UPROPERTY(EditDefaultsOnly, Category = "AbilitySystem")
	float GameNetUpdateFrequency = 100.f;
	
	UPROPERTY()
	URVitalAttributes* VitalAttributes;
	
	UPROPERTY()
	URCombatAttributeSet* CombatAttributes;
	
	UPROPERTY()
	URPrimaryAttributes* PrimaryAttributes;
};
