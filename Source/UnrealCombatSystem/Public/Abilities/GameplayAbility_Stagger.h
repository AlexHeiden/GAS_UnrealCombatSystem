#pragma once
#include "MontageGameplayAbility.h"
#include "GameplayAbility_Stagger.generated.h"

UCLASS()
class UGameplayAbility_Stagger: public UMontageGameplayAbility
{
	GENERATED_BODY()
public:
	UGameplayAbility_Stagger();

	UPROPERTY(EditDefaultsOnly, Category = "Ability")
	float KnockbackSpeed;

	UPROPERTY(EditDefaultsOnly, Category = "Ability")
	TSubclassOf<UGameplayEffect> PoiseResetEffectClass;
	
protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
};
