#include "AI/EnemyAIController.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "NPC/EnemyCharacter.h"

void AEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	const AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(InPawn);
	if (!Enemy || !Enemy->GetBehaviorTree())
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: no enemy or BehaviorTree set"), *GetClass()->GetName());
		return;
	}

	RunBehaviorTree(Enemy->GetBehaviorTree());

	if (UBlackboardComponent* BlackboardComponent = GetBlackboardComponent())
	{
		Blackboard->SetValueAsFloat(TEXT("AttackRange"), Enemy->GetAttackRange());
	}
}
