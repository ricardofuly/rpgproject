// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AttributeSets/RVitalAttributes.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayEffectExtension.h"
#include "Misc/RGameplayTags.h"
#include "Net/UnrealNetwork.h"

URVitalAttributes::URVitalAttributes()
	: Health(0.f),
	  MaxHealth(0.f),
	  HealthRegen(0.f),
	  Mana(0.f),
	  MaxMana(0.f),
	  ManaRegen(0.f),
	  Stamina(0.f),
	  MaxStamina(0.f),
	  StaminaRegen(0.f),
	  Damage(0.f),
	  Healing(0.f)
{
}

void URVitalAttributes::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME_CONDITION_NOTIFY(URVitalAttributes, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URVitalAttributes, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URVitalAttributes, HealthRegen, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URVitalAttributes, Mana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URVitalAttributes, MaxMana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URVitalAttributes, ManaRegen, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URVitalAttributes, Stamina, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URVitalAttributes, MaxStamina, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URVitalAttributes, StaminaRegen, COND_None, REPNOTIFY_Always);
}

void URVitalAttributes::PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const
{
	Super::PreAttributeBaseChange(Attribute, NewValue);

	if (Attribute == GetMaxHealthAttribute())
	{
		ClampAttribute(NewValue, 0.f, GetMaxHealth());
	}
	else if (Attribute == GetMaxManaAttribute())
	{
		ClampAttribute(NewValue, 0.f, GetMaxMana());
	}
	else if (Attribute == GetMaxStaminaAttribute())
	{
		ClampAttribute(NewValue, 0.f, GetMaxStamina());
	}
}

void URVitalAttributes::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetMaxHealthAttribute())
	{
		AdjustAttributeForMaxChange(Health, MaxHealth, NewValue, GetHealthAttribute());
	}
	else if (Attribute == GetMaxManaAttribute())
	{
		AdjustAttributeForMaxChange(Mana, MaxMana, NewValue, GetManaAttribute());
	}
	else if (Attribute == GetMaxStaminaAttribute())
	{
		AdjustAttributeForMaxChange(Stamina, MaxStamina, NewValue, GetStaminaAttribute());
	}
	else if (Attribute == GetHealthAttribute())
	{
		ClampAttribute(NewValue, 0.f, GetMaxHealth());
	}
	else if (Attribute == GetManaAttribute())
	{
		ClampAttribute(NewValue, 0.f, GetMaxMana());
	}
	else if (Attribute == GetStaminaAttribute())
	{
		ClampAttribute(NewValue, 0.f, GetMaxStamina());
	}
}

void URVitalAttributes::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	
	const FGameplayEffectContextHandle Context = Data.EffectSpec.GetEffectContext();
	AActor* TargetActor = Data.Target.GetAvatarActor();

	if (Data.EvaluatedData.Attribute ==  GetDamageAttribute())
	{
		const float LocalDamage = GetDamage();
		SetDamage(0.f);

		if (LocalDamage > 0.f)
		{
			SetHealth(FMath::Clamp(GetHealth() - LocalDamage, 0.f, GetMaxHealth()));
			
			const bool bIsServer = TargetActor && TargetActor->HasAuthority();

			if (GetHealth() <= 0.f)
			{
				if (bIsServer && !bOutOfHealth)
				{
					bOutOfHealth = true;
					
					bOutOfHealth = true;
 
					FGameplayEventData EventData;
					EventData.EventTag = RPG::Event_Death;
					EventData.Instigator = Context.GetOriginalInstigator();
					EventData.Target = TargetActor;
 
					UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(TargetActor, RPG::Event_Death, EventData);					
				}
			}
			else
			{
				bOutOfHealth = false;
			}
		}
	}
	else if (Data.EvaluatedData.Attribute == GetHealingAttribute())
	{
		const float LocalHealing = GetHealing();
		SetHealing(0.f);

		if (LocalHealing > 0.f)
		{
			SetHealth(FMath::Clamp(GetHealth() + LocalHealing, 0.f, GetMaxHealth()));
			bOutOfHealth = false;
		}
	}
	else if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(), 0.f, GetMaxHealth()));

		if (TargetActor && TargetActor->HasAuthority())
		{
			if (GetHealth() <= 0.f && !bOutOfHealth)
			{
				bOutOfHealth = true;

				FGameplayEventData EventData;
				EventData.EventTag = RPG::Event_Death;
				EventData.Instigator = Context.GetOriginalInstigator();
				EventData.Target = TargetActor;

				UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(TargetActor, RPG::Event_Death, EventData);
			}
			else if (GetHealth() > 0.f)
			{
				bOutOfHealth = false;
			}
		}
	}
	else if (Data.EvaluatedData.Attribute == GetManaAttribute())
	{
		SetMana(FMath::Clamp(GetMana(), 0.f, GetMaxMana()));

		if (GetMana() <= 0.f)
		{
			FGameplayEventData EventData;
			EventData.EventTag = RPG::Event_NoMana;
			EventData.Target = TargetActor;
			UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(TargetActor, RPG::Event_NoMana, EventData);
		}
	}
	else if (Data.EvaluatedData.Attribute == GetStaminaAttribute())
	{
		SetStamina(FMath::Clamp(GetStamina(), 0.f, GetMaxStamina()));

		if (GetStamina() <= 0.f)
		{
			FGameplayEventData EventData;
			EventData.EventTag = RPG::Event_NoStamina;
			EventData.Target = TargetActor;
			UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(TargetActor, RPG::Event_NoStamina, EventData);
		}
	}
}
