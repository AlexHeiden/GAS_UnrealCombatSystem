#pragma once

#include "Abilities/BaseGameplayAbility.h"
#include "Character/Components/MeleeTraceComponent.h"
#include "Data/AttackDataAsset.h"
#include "GameplayAbility_MeleeAttack.generated.h"

UCLASS()
class UGameplayAbility_MeleeAttack: public UBaseGameplayAbility
{
	GENERATED_BODY()
	
public:
	UGameplayAbility_MeleeAttack();

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Data")
	TObjectPtr<UAttackDataAsset> AttackData;
	
	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TSubclassOf<UGameplayEffect> DamageEffectClass;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TSubclassOf<UGameplayEffect> PoiseDamageEffectClass;
	
	UFUNCTION()
	void OnMontageCompleted();
	UFUNCTION()
	void OnMontageCancelled();
	
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

	virtual bool CheckCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;

	virtual void ApplyCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo) const override;
private:
	FGameplayEffectSpecHandle DamageSpecHandle;
	FGameplayEffectSpecHandle PoiseDamageSpecHandle;
	TWeakObjectPtr<UMeleeTraceComponent> ActiveTrace;

	UFUNCTION()
	void OnHitWindowOpen(FGameplayEventData Payload);
	UFUNCTION()
	void OnHitWindowClose(FGameplayEventData Payload);
	UFUNCTION()
	void OnTraceHit(const AActor* HitActor, const FHitResult& HitResult);
	
	void StartHitTrace();
	void StopHitTrace();
};
