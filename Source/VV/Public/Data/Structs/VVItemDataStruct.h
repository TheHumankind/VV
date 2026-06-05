// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/Assets/VVItemDataAsset.h"
#include "VVItemDataStruct.generated.h"

class AVVItemBase;

USTRUCT()
struct FItemDataStruct
{
	GENERATED_USTRUCT_BODY()

	FItemDataStruct() {};

	FItemDataStruct(UClass* InstanceStaticClass, int32 ItemAmount)
	{
		CurrentAmount = ItemAmount;
		ItemStaticClass = InstanceStaticClass;
	};
	
	int32 CurrentAmount = 0;
	
	FIntPoint InventoryStartPosition;

	UClass* ItemStaticClass;
};

UCLASS()
class UInventoryItemData : public UObject
{
	GENERATED_BODY()

public:
	void SetDynamicData(FItemDataStruct* NewItemDynamicData);
	void SetStaticData(UVVItemDataAsset* NewItemStaticData);
	FItemDataStruct* GetDynamicData();
	UVVItemDataAsset* GetStaticData();
	
private:
	FItemDataStruct* ItemDynamicData;
	UVVItemDataAsset* ItemStaticData;
};
