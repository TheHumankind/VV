// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/Assets/VVItemDataAsset.h"
#include "GameFramework/Actor.h"
#include "VVItemBase.generated.h"

class USphereComponent;

UCLASS()
class VV_API AVVItemBase : public AActor
{
	GENERATED_BODY()

public:
	AVVItemBase();

	FIntPoint GetItemDimensions() const;

	UMaterialInterface* GetItemIcon();

	int32 GetStuckAmount();

	UVVItemDataAsset* GetItemDataAsset();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere)
	USceneComponent* SceneComponent;
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* Mesh;
	UPROPERTY(EditAnywhere)
	USphereComponent* SphereVolume;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Item | Data")
	UVVItemDataAsset* ItemDataAsset;

	UPROPERTY(EditAnywhere, Category = "Item | Stats Data")
	int32 StackAmount = 1;
};
