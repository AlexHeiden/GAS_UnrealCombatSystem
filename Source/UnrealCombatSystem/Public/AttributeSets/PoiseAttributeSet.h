#pragma once
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "Macros/AttributeSetMacros.h"
#include "PoiseAttributeSet.generated.h"

UCLASS()
class UPoiseAttributeSet: public UAttributeSet
{
	GENERATED_BODY()
public:
	UPoiseAttributeSet();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Poise", ReplicatedUsing=OnRep_Poise)
	FGameplayAttributeData Poise;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Poise", ReplicatedUsing=OnRep_MaxPoise)
	FGameplayAttributeData MaxPoise;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Meta Attributes")
	FGameplayAttributeData IncomingPoiseDamage;

	UFUNCTION()
	virtual void OnRep_Poise(const FGameplayAttributeData& OldPoise);
	UFUNCTION()
	virtual void OnRep_MaxPoise(const FGameplayAttributeData& OldMaxPoise);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	ATTRIBUTE_ACCESSORS(UPoiseAttributeSet, Poise);
	ATTRIBUTE_ACCESSORS(UPoiseAttributeSet, MaxPoise);
	ATTRIBUTE_ACCESSORS(UPoiseAttributeSet, IncomingPoiseDamage);
};
