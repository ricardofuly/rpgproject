// Fill out your copyright notice in the Description page of Project Settings.


#include "RPGProject/Public/Characters/RCharacter.h"

#include "Player/RPlayerState.h"


// Sets default values
ARCharacter::ARCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ARCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ARCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void ARCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (ARPlayerState* PS = GetPlayerState<ARPlayerState>())
	{
		PS->InitActorInfo(PS, this);
	}
}

void ARCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	
	if (ARPlayerState* PS = GetPlayerState<ARPlayerState>())
	{
		PS->InitActorInfo(PS, this);
	}
}

class UAbilitySystemComponent* ARCharacter::GetAbilitySystemComponent() const
{
	if (ARPlayerState* PS = GetPlayerState<ARPlayerState>())
	{
		return PS->AbilitySystemComponent;
	}
	return nullptr;
}

