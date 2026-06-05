// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "VVItemDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class VV_API UVVItemDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	
	
	UPROPERTY(EditDefaultsOnly, Category = "Item | Data")
	FString ItemName;
	
	UPROPERTY(EditDefaultsOnly, Category = "Item | Data")
	UStaticMesh* ItemMesh;

	UPROPERTY(EditDefaultsOnly, Category = "Item | Inventory Data")
	bool IsStackable = false;
	
	UPROPERTY(EditDefaultsOnly, Category = "Item | Inventory Data")
	FIntPoint ItemInventoryDimensions;
	
	UPROPERTY(EditDefaultsOnly, Category = "Item | Inventory Data")
	UMaterialInstance* ItemInventoryIcon;
};
