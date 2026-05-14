// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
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

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere)
	USceneComponent* SceneComponent;
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* Mesh;
	UPROPERTY(EditAnywhere)
	USphereComponent* SphereVolume;



private:
	UPROPERTY(EditAnywhere, Category = "Item Info | Inventory")
	FIntPoint ItemDimensions = FIntPoint(0, 0);

	UPROPERTY(EditAnywhere, Category = "Item Info | UI")
	UMaterialInterface* Icon;
	
};
