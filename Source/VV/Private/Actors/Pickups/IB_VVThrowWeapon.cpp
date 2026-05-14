// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/Pickups/IB_VVThrowWeapon.h"


// Sets default values
AIB_VVThrowWeapon::AIB_VVThrowWeapon()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AIB_VVThrowWeapon::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AIB_VVThrowWeapon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

