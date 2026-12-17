#include "Abilities/Character/Melee/GameplayAbility_MeleeAttack.h"

#include "Data/CombatTags.h"
#include "GameplayEffects/ExecCalc_Damage.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "AttributeSets/AttackAttributeSet.h"
#include "AbilitySystemGlobals.h"
#include "Character/BaseCharacter.h"

UGameplayAbility_MeleeAttack::UGameplayAbility_MeleeAttack()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UGameplayAbility_MeleeAttack::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	if (!DamageEffectClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: DamageEffectClass not set"), *GetClass()->GetName());
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (!PoiseDamageEffectClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: PoiseDamageEffectClass not set"), *GetClass()->GetName());
	}

	if (!AttackData || !AttackData->Montage || !AttackData->HitSourceTag.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: AttackData is invalid"), *GetClass()->GetName());
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: Failed to commit ability"), *GetClass()->GetName());
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UAbilityTask_WaitGameplayEvent* WaitHitWindowOpenTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this,
		TAG_Event_HitWindow_Open,
		nullptr,
		false,
		true
	);
	if (!WaitHitWindowOpenTask)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: WaitHitWindowOpenTask failed to be created"), *GetClass()->GetName());
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	WaitHitWindowOpenTask->EventReceived.AddDynamic(this, &UGameplayAbility_MeleeAttack::OnHitWindowOpen);
	WaitHitWindowOpenTask->ReadyForActivation();

	UAbilityTask_WaitGameplayEvent* WaitHitWindowCloseTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this,
		TAG_Event_HitWindow_Close,
		nullptr,
		false,
		true
		);
	if (!WaitHitWindowCloseTask)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: WaitHitWindowCloseTask failed to be created"), *GetClass()->GetName());
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	WaitHitWindowCloseTask->EventReceived.AddDynamic(this, &UGameplayAbility_MeleeAttack::OnHitWindowClose);
	WaitHitWindowCloseTask->ReadyForActivation();
	
	UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this,
		NAME_None,
		AttackData->Montage,
		1.0f,
		NAME_None,
		false,
		1.0f);
	if (!MontageTask)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: MontageTask failed to be created"), *GetClass()->GetName());
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	MontageTask->OnCompleted.AddDynamic(this, &UGameplayAbility_MeleeAttack::OnMontageCompleted);
	MontageTask->OnCancelled.AddDynamic(this, &UGameplayAbility_MeleeAttack::OnMontageCancelled);
	MontageTask->OnInterrupted.AddDynamic(this, &UGameplayAbility_MeleeAttack::OnMontageCancelled);
	MontageTask->OnBlendOut.AddDynamic(this, &UGameplayAbility_MeleeAttack::OnMontageCompleted);

	MontageTask->ReadyForActivation();
}

void UGameplayAbility_MeleeAttack::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	StopHitTrace();
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

bool UGameplayAbility_MeleeAttack::CheckCost(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!AttackData || !ActorInfo || !ActorInfo->AbilitySystemComponent.IsValid())
	{
		return false;
	}

	const UStaminaAttributeSet* Stamina = ActorInfo->AbilitySystemComponent->GetSet<UStaminaAttributeSet>();
	return Stamina && Stamina->GetStamina() >= AttackData->StaminaCost;
}

void UGameplayAbility_MeleeAttack::ApplyCost(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const
{
	if (!CostGameplayEffectClass || !AttackData)
	{
		return;
	}

	FGameplayEffectSpecHandle Spec = MakeOutgoingGameplayEffectSpec(
		Handle, ActorInfo, ActivationInfo, CostGameplayEffectClass, GetAbilityLevel(Handle, ActorInfo));
	if (!Spec.IsValid())
	{
		return;
	}
	
	Spec.Data->SetSetByCallerMagnitude(TAG_Data_Cost_Stamina, -AttackData->StaminaCost);
	ApplyGameplayEffectSpecToOwner(Handle, ActorInfo, ActivationInfo, Spec);
}

void UGameplayAbility_MeleeAttack::OnMontageCompleted()
{
	EndAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true, false);
}

void UGameplayAbility_MeleeAttack::OnMontageCancelled()
{
	EndAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true, true);
}

void UGameplayAbility_MeleeAttack::OnHitWindowOpen(FGameplayEventData Payload)
{
	StartHitTrace();
}

void UGameplayAbility_MeleeAttack::OnHitWindowClose(FGameplayEventData Payload)
{
	StopHitTrace();
}

void UGameplayAbility_MeleeAttack::StartHitTrace()
{
	StopHitTrace();

	ABaseCharacter* BaseCharacter = Cast<ABaseCharacter>(GetAvatarActorFromActorInfo());
	if (!BaseCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: Failed to retrieve BaseCharacter"), *GetClass()->GetName());
		return;
	}
	
	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();
	if (!SourceASC)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: Failed to retrieve ASC from source"), *GetClass()->GetName());
		return;
	}

	//TODO: iterate over multiple hit source tags for possibility of multiple weapons' attack
	UMeleeTraceComponent* TraceComponent = BaseCharacter->FindMeleeTraceComponent(AttackData->HitSourceTag);
	if (!TraceComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: Failed to retrieve MeleeTraceComponent from source"), *GetClass()->GetName());
		return;
	}
	
	FGameplayEffectContextHandle ContextHandle = SourceASC->MakeEffectContext();
	ContextHandle.AddSourceObject(this);
	DamageSpecHandle = SourceASC->MakeOutgoingSpec(
		DamageEffectClass, GetAbilityLevel(), ContextHandle);
	if (!DamageSpecHandle.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: Failed to create GameplayEffectSpec for Damage"), *GetClass()->GetName());
		return;
	}

	DamageSpecHandle.Data->SetSetByCallerMagnitude(TAG_Data_Damage_Multiplier, AttackData->DamageMultiplier);

	if (PoiseDamageEffectClass && AttackData->PoiseDamage > 0.f)
	{
		PoiseDamageSpecHandle = SourceASC->MakeOutgoingSpec(
			PoiseDamageEffectClass, GetAbilityLevel(), ContextHandle);
		if (!PoiseDamageSpecHandle.IsValid())
		{
			UE_LOG(LogTemp, Warning, TEXT("%s: Failed to create GameplayEffectSpec for PoiseDamage"), *GetClass()->GetName());
			return;
		}

		PoiseDamageSpecHandle.Data->SetSetByCallerMagnitude(TAG_Data_Damage_Poise, AttackData->PoiseDamage);
	}
	
	ActiveTrace = TraceComponent;
	TraceComponent->OnTraceHit.AddDynamic(this, &UGameplayAbility_MeleeAttack::OnTraceHit);

	if (!TraceComponent->StartHitTrace())
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: hit trace failed to start"), *GetClass()->GetName());
		StopHitTrace();
	}
}

void UGameplayAbility_MeleeAttack::StopHitTrace()
{
	if (UMeleeTraceComponent* TraceComponent = ActiveTrace.Get())
	{
		TraceComponent->StopHitTrace();
		TraceComponent->OnTraceHit.RemoveDynamic(this, &UGameplayAbility_MeleeAttack::OnTraceHit);
	}
	ActiveTrace.Reset();
	DamageSpecHandle.Clear();
	PoiseDamageSpecHandle.Clear();
}

void UGameplayAbility_MeleeAttack::OnTraceHit(const AActor* HitActor, const FHitResult& HitResult)
{
	if (!HasAuthority(&CurrentActivationInfo))
	{
		return;
	}
	
	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();
	if (!SourceASC  || !DamageSpecHandle.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: missing source ASC or damage spec"), *GetClass()->GetName());
		return;
	}
	
	UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(HitActor);
	if (!TargetASC)
	{
		return;
	}

	SourceASC->ApplyGameplayEffectSpecToTarget(*DamageSpecHandle.Data.Get(), TargetASC);

	if (PoiseDamageSpecHandle.IsValid())
	{
		SourceASC->ApplyGameplayEffectSpecToTarget(*PoiseDamageSpecHandle.Data.Get(), TargetASC);
	}
}
