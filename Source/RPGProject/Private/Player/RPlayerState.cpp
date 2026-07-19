// Fill out your copyright notice in the Description page of Project Settings.


#include "RPGProject/Public/Player/RPlayerState.h"

#include "AbilitySystem/AttributeSets/RCombatAttributeSet.h"
#include "AbilitySystem/AttributeSets/RPrimaryAttributes.h"
#include "AbilitySystem/AttributeSets/RVitalAttributes.h"

ARPlayerState::ARPlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<URAbilitySystem>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(ReplicationMode);
	
	SetNetUpdateFrequency(GameNetUpdateFrequency);
	
	VitalAttributes = CreateDefaultSubobject<URVitalAttributes>(TEXT("VitalAttributes"));
	CombatAttributes = CreateDefaultSubobject<URCombatAttributeSet>(TEXT("CombatAttributes"));
	PrimaryAttributes = CreateDefaultSubobject<URPrimaryAttributes>(TEXT("PrimaryAttributes"));
}

void ARPlayerState::InitActorInfo(APlayerState* PlayerState, APawn* Pawn)
{
	AbilitySystemComponent->InitAbilityActorInfo(PlayerState, Pawn);
}

void ARPlayerState::BeginPlay()
{
	Super::BeginPlay();
	
	InitActorInfo(this, GetPawn());
}
