#pragma once
#include "BaseGameplayAbility.h"
#include "Abilities/GameplayAbility.h"
#include "Data/AbilityDataAsset.h"
#include "GameplayAbility_Dodge.generated.h"

UCLASS()
class UGameplayAbility_Dodge: public UBaseGameplayAbility
{
	GENERATED_BODY()
public:
	UGameplayAbility_Dodge();

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Dodge")
	TObjectPtr<UAbilityDataAsset> DodgeData;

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
	UFUNCTION()
	void OnIFramesOpen(FGameplayEventData Payload);
	UFUNCTION()
	void OnIFramesClose(FGameplayEventData Payload);

	bool bIsInvulnerable = false;
};
