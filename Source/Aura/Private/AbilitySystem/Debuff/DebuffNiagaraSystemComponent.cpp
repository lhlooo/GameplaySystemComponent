// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Debuff/DebuffNiagaraSystemComponent.h"
#include <Interaction/CombatInterface.h>
#include <AbilitySystemComponent.h>
#include <AbilitySystemBlueprintLibrary.h>

UDebuffNiagaraSystemComponent::UDebuffNiagaraSystemComponent()
{
	bAutoActivate = false;
}

void UDebuffNiagaraSystemComponent::BeginPlay()
{
	Super::BeginPlay();
	ICombatInterface* CombatInterface = Cast<ICombatInterface>(GetOwner());
	if (UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner())){
		ASC->RegisterGameplayTagEvent(DebuffTag, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &UDebuffNiagaraSystemComponent::DebuffTagChanged);
	}
	else if (CombatInterface) {
		CombatInterface->GetOnASCRegisteredDelegate().AddLambda(
			[this](UAbilitySystemComponent* NewASC) {
				NewASC->RegisterGameplayTagEvent(DebuffTag, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &UDebuffNiagaraSystemComponent::DebuffTagChanged);
			});
	}
	if (CombatInterface) {
		CombatInterface->GetOnDeathDelegate().AddDynamic(this, &UDebuffNiagaraSystemComponent::OnOwnerDeath);
	}
}

void UDebuffNiagaraSystemComponent::DebuffTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	const bool bOwnerVaild = IsValid(GetOwner());
	const bool bOwnerAlive = GetOwner()->Implements<UCombatInterface>() && !ICombatInterface::Execute_IsDead(GetOwner());
	if (NewCount > 0 && bOwnerVaild && bOwnerAlive) Activate();
	else Deactivate();
}

void UDebuffNiagaraSystemComponent::OnOwnerDeath(AActor* DeadActor)
{
	Deactivate();
}
