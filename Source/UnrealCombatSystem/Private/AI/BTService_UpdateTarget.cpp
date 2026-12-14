#include "AI/BTService_UpdateTarget.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NPC/EnemyCharacter.h"

UBTService_UpdateTarget::UBTService_UpdateTarget()
{
	NodeName = TEXT("Update Target");
	Interval = 0.2f;
	RandomDeviation = 0.05f;

	TargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_UpdateTarget, TargetKey),
		AActor::StaticClass());
	TargetKey.AddBoolFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_UpdateTarget, InAttackRangeKey));
}

void UBTService_UpdateTarget::InitializeFromAsset(UBehaviorTree& Asset)
{
	Super::InitializeFromAsset(Asset);
	if (const UBlackboardData* BlackboardData = GetBlackboardAsset())
	{
		TargetKey.ResolveSelectedKey(*BlackboardData);
		InAttackRangeKey.ResolveSelectedKey(*BlackboardData);
	}
}

void UBTService_UpdateTarget::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	UBlackboardComponent* BlackboardComponent = OwnerComp.GetBlackboardComponent();
	AAIController* AIController = OwnerComp.GetAIOwner();
	AEnemyCharacter* Enemy = AIController ? Cast<AEnemyCharacter>(AIController->GetPawn()) : nullptr;
	if (!BlackboardComponent || !Enemy)
	{
		return;
	}

	APawn* Player = UGameplayStatics::GetPlayerPawn(Enemy, 0);
	const float Distance = Player
		? FVector::Dist(Enemy->GetActorLocation(), Player->GetActorLocation())
		: TNumericLimits<float>::Max();
	if (!Player || Enemy->IsDead() || Distance > Enemy->GetAggroRadius())
	{
		BlackboardComponent->ClearValue(TargetKey.SelectedKeyName);
		BlackboardComponent->SetValueAsFloat(InAttackRangeKey.SelectedKeyName, false);
		return;
	}

	BlackboardComponent->SetValueAsObject(TargetKey.SelectedKeyName, Player);
	BlackboardComponent->SetValueAsBool(InAttackRangeKey.SelectedKeyName, Distance <= Enemy->GetAttackRange());
}
