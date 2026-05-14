// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/VVCharacterBase.h"

#include "Components/VVInventoryComponent.h"

AVVCharacterBase::AVVCharacterBase()
{
	PrimaryActorTick.bCanEverTick = false;
	InventoryComponent = CreateDefaultSubobject<UVVInventoryComponent>(TEXT("InventoryComponent"));
}

UVVInventoryComponent* AVVCharacterBase::GetInventoryComponent()
{
	return InventoryComponent;
}
