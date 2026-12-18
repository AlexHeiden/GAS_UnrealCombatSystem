#include "AttributeSets/PoiseAttributeSet.h"

#include "GameplayEffectExtension.h"
#include "Data/CombatTags.h"
#include "Net/UnrealNetwork.h"

UPoiseAttributeSet::UPoiseAttributeSet()
{
	InitPoise(100.f);
	InitMaxPoise(100.f);
}

void UPoiseAttributeSet::OnRep_Poise(const FGameplayAttributeData& OldPoise)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UPoiseAttributeSet, Poise, OldPoise);
}

void UPoiseAttributeSet::OnRep_MaxPoise(const FGameplayAttributeData& OldMaxPoise)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UPoiseAttributeSet, MaxPoise, OldMaxPoise);
}

void UPoiseAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UPoiseAttributeSet, Poise, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UPoiseAttributeSet, MaxPoise, COND_None, REPNOTIFY_Always);
}

void UPoiseAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetPoiseAttribute())
	{
		NewValue = FMath::Clamp<float>(NewValue, 0.f, GetMaxPoise());
	}
}

void UPoiseAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	if (Data.EvaluatedData.Attribute == GetIncomingPoiseDamageAttribute())
	{
		const float OldPoise = GetPoise();
		float ClampedDamage = FMath::Max(GetIncomingPoiseDamage(), 0.f);
		SetPoise(FMath::Clamp(GetPoise() - ClampedDamage, 0.f, GetMaxPoise()));
		SetIncomingPoiseDamage(0.f);

		UAbilitySystemComponent& TargetASC = Data.Target;
		if (GetPoise() <= 0.f && OldPoise > 0.f && !TargetASC.HasMatchingGameplayTag(TAG_State_Staggered))
		{
			FGameplayEventData Payload;
			Payload.EventTag = TAG_Event_Poise_Broken;
			Payload.Instigator = Data.EffectSpec.GetContext().GetOriginalInstigator();
			Payload.Target = GetOwningActor();
			Payload.ContextHandle = Data.EffectSpec.GetContext();
			TargetASC.HandleGameplayEvent(TAG_Event_Poise_Broken, &Payload);
		}
	}
	else if (Data.EvaluatedData.Attribute == GetPoiseAttribute())
	{
		SetPoise(FMath::Clamp(GetPoise(), 0.f, GetMaxPoise()));
	}
}
