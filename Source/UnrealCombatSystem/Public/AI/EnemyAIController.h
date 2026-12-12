#pragma once
#include "AIController.h"
#include "EnemyAIController.generated.h"

UCLASS()
class AEnemyAIController: public AAIController
{
	GENERATED_BODY()
protected:
	virtual void OnPossess(APawn* InPawn) override;
};
