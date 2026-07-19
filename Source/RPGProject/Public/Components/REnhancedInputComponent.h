// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "Data/RInputConfig.h"
#include "REnhancedInputComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RPGPROJECT_API UREnhancedInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UREnhancedInputComponent();
	
	template<typename UserObject, typename CallbackFunc>
	void BindNativeAction(const URInputConfig* InputConfig, const FGameplayTag& InputTag, ETriggerEvent TriggerEvent, UserObject* ContextObject, CallbackFunc Func);
	
	template<typename UserObject, typename CallbackFunc>
	void BindAbilityAction(const URInputConfig* InputConfig, UserObject* ContextObject, CallbackFunc InputPressFunc, CallbackFunc InputReleaseFunc);
};

template <typename UserObject, typename CallbackFunc>
void UREnhancedInputComponent::BindNativeAction(const URInputConfig* InputConfig, const FGameplayTag& InputTag,
	ETriggerEvent TriggerEvent, UserObject* ContextObject, CallbackFunc Func)
{
	checkf(InputConfig, TEXT("InputConfig is null!, cannot bind input action!"));

	if (UInputAction* FoundAction = InputConfig->FindNativeInputAction(InputTag))
	{
		BindAction(FoundAction, TriggerEvent, ContextObject, Func);
	}
}

template <typename UserObject, typename CallbackFunc>
void UREnhancedInputComponent::BindAbilityAction(const URInputConfig* InputConfig, UserObject* ContextObject,
	CallbackFunc InputPressFunc, CallbackFunc InputReleaseFunc)
{
	checkf(InputConfig, TEXT("InputConfig is null!, cannot bind ability action!"));

	for (const FRInputActionConfig& AbilityActionConfig : InputConfig->AbilityInputActions)
	{
		if (!AbilityActionConfig.IsValid()) continue;
		
		BindAction(AbilityActionConfig.InputAction, ETriggerEvent::Started, ContextObject, InputPressFunc, AbilityActionConfig.InputTag);
		BindAction(AbilityActionConfig.InputAction, ETriggerEvent::Completed, ContextObject, InputReleaseFunc, AbilityActionConfig.InputTag);
	}
}
