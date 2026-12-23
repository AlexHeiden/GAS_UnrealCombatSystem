#include "AI/EnemyAIController.h"

#include "AbilitySystemGlobals.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Data/CombatTags.h"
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

	if (UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(InPawn))
	{
		ASC->RegisterGameplayTagEvent(TAG_State_Staggered, EGameplayTagEventType::NewOrRemoved)
			.AddUObject(this, &AEnemyAIController::OnStaggerTagChanged);
	}
}

void AEnemyAIController::OnStaggerTagChanged(const FGameplayTag Tag, int32 NewCount)
{
	if (UBlackboardComponent* BlackboardComponent = GetBlackboardComponent())
	{
		BlackboardComponent->SetValueAsBool(TEXT("bIsStaggered"), NewCount > 0);
	}

	if (NewCount > 0)
	{
		StopMovement();
	}
}

