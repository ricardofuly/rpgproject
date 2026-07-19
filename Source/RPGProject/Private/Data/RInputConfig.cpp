// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/RInputConfig.h"

URInputConfig::URInputConfig()
{
}

UInputAction* URInputConfig::FindNativeInputAction(const FGameplayTag& InputTag) const
{
	for (const FRInputActionConfig& InputActionConfig : NativeInputActions)
	{
		if (InputActionConfig.InputTag ==  InputTag && InputActionConfig.InputAction)
		{
			return InputActionConfig.InputAction;
		}
	}
	return nullptr;
}
