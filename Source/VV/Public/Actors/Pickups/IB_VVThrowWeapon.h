// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/VVItemBase.h"
#include "IB_VVThrowWeapon.generated.h"

UCLASS()
class VV_API AIB_VVThrowWeapon : public AVVItemBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AIB_VVThrowWeapon();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
