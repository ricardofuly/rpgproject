// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RPGProject/Public/Characters/RCharacter.h"
#include "RPlayerCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;

UCLASS()
class RPGPROJECT_API ARPlayerCharacter : public ARCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ARPlayerCharacter();
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly, Category= "Components")
	TObjectPtr<USpringArmComponent> CameraBoom;
	
	UPROPERTY(EditDefaultsOnly, Category= "Components")
	TObjectPtr<UCameraComponent> FollowCamera;
};
