#pragma once
#include "BaseGameplayAbility.h"
#include "Data/AbilityDataAsset.h"
#include "MontageGameplayAbility.generated.h"

UCLASS()
class UMontageGameplayAbility: public UBaseGameplayAbility
{
	GENERATED_BODY()
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Abilities")
	TObjectPtr<UAbilityDataAsset> AbilityData;

	UFUNCTION()
	void OnMontageCompleted();
	UFUNCTION()
	void OnMontageCancelled();
};
