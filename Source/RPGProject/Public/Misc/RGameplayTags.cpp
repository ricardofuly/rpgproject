#include "RGameplayTags.h"

namespace RPG
{
	UE_DEFINE_GAMEPLAY_TAG(Input_Move, "Input.Move");
	UE_DEFINE_GAMEPLAY_TAG(Input_Look, "Input.Look");
	UE_DEFINE_GAMEPLAY_TAG(Input_Jump, "Input.Jump");
	UE_DEFINE_GAMEPLAY_TAG(Input_Toggleable, "Input.Toggleable");
	UE_DEFINE_GAMEPLAY_TAG(Input_MustBeHeld, "Input.MustBeHeld");
	
	// Event Tags
	UE_DEFINE_GAMEPLAY_TAG(Event_Death, "Event.Death");
	UE_DEFINE_GAMEPLAY_TAG(Event_NoMana, "Event.NoMana");
	UE_DEFINE_GAMEPLAY_TAG(Event_NoStamina, "Event.NoStamina");
	UE_DEFINE_GAMEPLAY_TAG(Event_LevelUp, "Event.LevelUp");
	
	// State Tags
	UE_DEFINE_GAMEPLAY_TAG(State_Combat, "State.Combat")
	
	// Data Tags
	UE_DEFINE_GAMEPLAY_TAG(Data_Damage_Critical, "Data.Damage.Critical")
	UE_DEFINE_GAMEPLAY_TAG(Data_Damage_Dodged, "Data.Damage.Dodged")
	
	FName const RPG::Player(TEXT("Player"));
}
