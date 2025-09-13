// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NiagaraComponent.h"
#include <GameplayTagContainer.h>
#include "DebuffNiagaraSystemComponent.generated.h"
/**
 * 
 */
UCLASS()
class AURA_API UDebuffNiagaraSystemComponent : public UNiagaraComponent
{
	GENERATED_BODY()
public:
	UDebuffNiagaraSystemComponent();

	UPROPERTY(VisibleAnywhere)
	FGameplayTag DebuffTag;

protected:
	virtual void BeginPlay() override;
	void DebuffTagChanged(const FGameplayTag CallbackTag, int32 NewCount);

	UFUNCTION()
	void OnOwnerDeath(AActor* DeadActor);
};
