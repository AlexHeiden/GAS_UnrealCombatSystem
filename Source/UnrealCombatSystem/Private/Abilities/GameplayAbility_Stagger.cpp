#include "Abilities/GameplayAbility_Stagger.h"

#include "Data/CombatTags.h"
#include "Evaluation/IMovieSceneEvaluationHook.h"

UGameplayAbility_Stagger::UGameplayAbility_Stagger()
{
	FAbilityTriggerData TriggerData;
	TriggerData.TriggerTag = TAG_Event_Poise_Broken;
	TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(TriggerData);

	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
}

void UGameplayAbility_Stagger::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
www	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}
