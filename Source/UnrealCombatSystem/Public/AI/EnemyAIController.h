#pragma once
#include "AIController.h"
#include "GameplayTagContainer.h"
#include "EnemyAIController.generated.h"

UCLASS()
class AEnemyAIController: public AAIController
{
	GENERATED_BODY()
protected:
	virtual void OnPossess(APawn* InPawn) override;
	void OnStaggerTagChanged(const FGameplayTag Tag, int32 NewCount);
};
