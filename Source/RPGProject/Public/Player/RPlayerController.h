// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/PlayerController.h"
#include "RPlayerController.generated.h"

class URInputConfig;
struct FInputActionValue;
/**
 * 
 */
UCLASS()
class RPGPROJECT_API ARPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	ARPlayerController();
	
	virtual void SetupInputComponent() override;
	
protected:
	virtual  void BeginPlay() override;
	
	void HandleMove(const FInputActionValue& Value);
	void HandleLook(const FInputActionValue& Value);
	void HandleJump(const FInputActionValue& Value);
	
	void AbilityInputPressed(FGameplayTag InputTag);
	void AbilityInputReleased(FGameplayTag InputTag);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	URInputConfig* InputConfig;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	FVector2D Sensitivity = FVector2D(1.f, 1.f);
};
