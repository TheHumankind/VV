// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/VVItemBase.h"
#include "IB_VVMeleeWeapon.generated.h"

UCLASS()
class VV_API AIB_VVMeleeWeapon : public AVVItemBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AIB_VVMeleeWeapon();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
