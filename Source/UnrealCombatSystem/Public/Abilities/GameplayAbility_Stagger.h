#pragma once
#include "MontageGameplayAbility.h"
#include "GameplayAbility_Stagger.generated.h"

UCLASS()
class UGameplayAbility_Stagger: public UMontageGameplayAbility
{
	GENERATED_BODY()
public:
	UGameplayAbility_Stagger();

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;
};
