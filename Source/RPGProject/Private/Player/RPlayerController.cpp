// Fill out your copyright notice in the Description page of Project Settings.


#include "RPGProject/Public/Player/RPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "AbilitySystem/RAbilitySystem.h"
#include "Components/REnhancedInputComponent.h"
#include "Data/RInputConfig.h"
#include "GameFramework/Character.h"
#include "Misc/RGameplayTags.h"
#include "Player/RPlayerState.h"

ARPlayerController::ARPlayerController()
{
}

void ARPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (!IsValid(InputSubsystem)) return;
	
	InputSubsystem->AddMappingContext(InputConfig->DefaultInputMappingContext, 0);
	
	UREnhancedInputComponent* EnhancedInputComponent = Cast<UREnhancedInputComponent>(InputComponent);
	if (!IsValid(EnhancedInputComponent)) return;
	
	EnhancedInputComponent->BindNativeAction(InputConfig, RPG::Input_Move, ETriggerEvent::Triggered, this, &ARPlayerController::HandleMove);
	EnhancedInputComponent->BindNativeAction(InputConfig, RPG::Input_Look, ETriggerEvent::Triggered, this, &ARPlayerController::HandleLook);
	EnhancedInputComponent->BindNativeAction(InputConfig, RPG::Input_Jump, ETriggerEvent::Triggered, this, &ARPlayerController::HandleJump);
	EnhancedInputComponent->BindNativeAction(InputConfig, RPG::Input_Jump, ETriggerEvent::Completed, this, &ARPlayerController::HandleJump);
	
}

void ARPlayerController::BeginPlay()
{
	Super::BeginPlay();
}

void ARPlayerController::HandleMove(const FInputActionValue& Value)
{
	if (APawn* ControlledPawn = GetPawn())
	{
		FVector2D MovementVector = Value.Get<FVector2D>();
		if (MovementVector.IsNearlyZero()) return;
		
		FRotator ControlRot = GetControlRotation();
		
		FRotator YawRot(0.f, ControlRot.Yaw, 0.f);
		
		const FVector ForwardDirection = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);
		
		ControlledPawn->AddMovementInput(ForwardDirection, MovementVector.Y);
		ControlledPawn->AddMovementInput(RightDirection, MovementVector.X);
	}
}

void ARPlayerController::HandleLook(const FInputActionValue& Value)
{
	FVector2D LookAxis = Value.Get<FVector2D>();
	if (LookAxis.IsNearlyZero()) return;
	
	AddYawInput(LookAxis.X * Sensitivity.X);
	AddPitchInput(LookAxis.Y * Sensitivity.Y);
}

void ARPlayerController::HandleJump(const FInputActionValue& Value)
{
	// Placeholder, till we have an ability to jump
	bool isJumping = Value.Get<bool>();
	
	if (isJumping)
	{
		if (APawn* ControlledPawn = GetPawn())
		{
			if (ACharacter* ControlledCharacter = Cast<ACharacter>(ControlledPawn))
			{
				ControlledCharacter->Jump();
			}
		}
	}
	else
	{
		if (APawn* ControlledPawn = GetPawn())
		{
			if (ACharacter* ControlledCharacter = Cast<ACharacter>(ControlledPawn))
			{
				ControlledCharacter->StopJumping();
			}
		}
	}
}

void ARPlayerController::AbilityInputPressed(FGameplayTag InputTag)
{
	if (ARPlayerState* PS = GetPlayerState<ARPlayerState>())
	{
		URAbilitySystem* ASC = PS->AbilitySystemComponent;
		if (ASC)
		{
			ASC->OnAbilityInputPressed(InputTag);
		}
	}
}

void ARPlayerController::AbilityInputReleased(FGameplayTag InputTag)
{
	if (ARPlayerState* PS = GetPlayerState<ARPlayerState>())
	{
		URAbilitySystem* ASC = PS->AbilitySystemComponent;
		if (ASC)
		{
			ASC->OnAbilityInputReleased(InputTag);
		}
	}
}
