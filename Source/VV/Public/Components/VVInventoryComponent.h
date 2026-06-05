// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/VVItemBase.h"
#include "Components/ActorComponent.h"
#include "VVInventoryComponent.generated.h"

class AVVItemBase;
class UInventoryItemData;

DECLARE_MULTICAST_DELEGATE_OneParam(FItemAddedDelegate, UInventoryItemData*);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class VV_API UVVInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Inventory | Mapping")
	int32 Columns = 10;
	UPROPERTY(EditAnywhere, Category = "Inventory | Mapping")
	int32 Rows = 10;
	UPROPERTY(EditAnywhere, Category = "Inventory | Mapping")
	float TileSize = 10;
	
	UVVInventoryComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	TArray<UInventoryItemData*> Items;
	bool TryAddItem(AVVItemBase* ItemToAdd);
	bool IsRoomAvailable(UInventoryItemData* ItemToAdd, int32 TopLeftIndex);
	FIntPoint IndexToTile(int32 Index);
	int32 TileToIndex(FIntPoint Tile);
	bool IsTileValid(FIntPoint Tile);
	bool GetResultAtIndex(int32 Index);
	UInventoryItemData* GetItemAtIndex(int32 Index);
	void AddItemAt(UInventoryItemData* ItemToAdd, int32 TopLeftIndex);
	TMap<UInventoryItemData*, FIntPoint> GetAllItems();
	bool RemoveItem(UInventoryItemData* ItemToRemove);
	
	FItemAddedDelegate OnItemAdded;
protected:
	virtual void BeginPlay() override;
	TMap<UInventoryItemData*, FIntPoint> AllItems;
	
	
};
