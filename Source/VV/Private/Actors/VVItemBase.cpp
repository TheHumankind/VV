// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/VVItemBase.h"

#include "Components/SphereComponent.h"

AVVItemBase::AVVItemBase()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SphereVolume = CreateDefaultSubobject<USphereComponent>(TEXT("SphereVolume"));
	SetRootComponent(SceneComponent);
	SphereVolume->SetupAttachment(SceneComponent);
	Mesh->SetupAttachment(SceneComponent);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

FIntPoint AVVItemBase::GetItemDimensions() const
{
	return ItemDataAsset->ItemInventoryDimensions;
}

UMaterialInterface* AVVItemBase::GetItemIcon()
{
	UMaterialInstance* MaterialInstance = ItemDataAsset->ItemInventoryIcon;
	UMaterialInterface* MaterialInterface = Cast<UMaterialInterface>(MaterialInstance);
	return MaterialInstance;
}

int32 AVVItemBase::GetStuckAmount()
{
	return StackAmount;
}

UVVItemDataAsset* AVVItemBase::GetItemDataAsset()
{
	if (!ItemDataAsset) return nullptr;
	return ItemDataAsset;
}

void AVVItemBase::BeginPlay()
{
	Super::BeginPlay();
	Mesh->SetStaticMesh(ItemDataAsset->ItemMesh);
}
