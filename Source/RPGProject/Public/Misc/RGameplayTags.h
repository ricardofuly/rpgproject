#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace RPG
{
	// Input Tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_Move);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_Look);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_Jump);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_Toggleable);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_MustBeHeld);
	
	// Event Tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Death);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_NoMana);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_NoStamina);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_LevelUp);
	
	// State Tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Combat);
	
	// Data Tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Damage_Critical);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Damage_Dodged);
	
	
	extern FName const Player;
}
