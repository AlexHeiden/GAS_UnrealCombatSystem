#pragma once
#include "BehaviorTree/BehaviorTree.h"
#include "Character/BaseCharacter.h"
#include "EnemyCharacter.generated.h"

UCLASS()
class AEnemyCharacter: public ABaseCharacter
{
	GENERATED_BODY()
public:
	AEnemyCharacter();

	UBehaviorTree* GetBehaviorTree() const {return BehaviorTree;};
	float GetAggroRadius() const {return AggroRadius;};
	float GetAttackRange() const {return AttackRange;};
	bool IsDead() const {return  bIsDead;};

	virtual void PossessedBy(AController* NewController) override;

protected:
	UPROPERTY(EditDefaultsOnly, Category="AI")
	TObjectPtr<UBehaviorTree> BehaviorTree;
	UPROPERTY(EditDefaultsOnly, Category="AI", meta=(ClampMin="0.0"))
	float AggroRadius = 1500.f;
	UPROPERTY(EditDefaultsOnly, Category="AI", meta=(ClampMin="0.0"))
	float AttackRange = 150.f;

	UPROPERTY(EditDefaultsOnly, Category="Death", meta=(ClampMin="0.0"))
	float DeathLifeSpan = 3.f;
	
	virtual void HandleDeath();

private:
	void OnHealthChanged(const FOnAttributeChangeData& Data);
	bool bIsDead = false;

	FDelegateHandle HealthChangedHandle;
};
