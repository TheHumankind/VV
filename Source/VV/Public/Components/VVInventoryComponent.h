// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VVInventoryComponent.generated.h"

DECLARE_MULTICAST_DELEGATE(FItemAddedDelegate);

class AVVItemBase;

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

	TArray<AVVItemBase*> Items;
	bool TryAddItem(AVVItemBase* ItemToAdd);
	bool IsRoomAvailable(AVVItemBase* ItemToAdd, int32 TopLeftIndex);
	FIntPoint IndexToTile(int32 Index);
	int32 TileToIndex(FIntPoint Tile);
	bool IsTileValid(FIntPoint Tile);
	bool GetResultAtIndex(int32 Index);
	AVVItemBase* GetItemAtIndex(int32 Index);
	void AddItemAt(AVVItemBase* ItemToAdd, int32 TopLeftIndex);
	TMap<AVVItemBase*, FIntPoint> GetAllItems();

	FItemAddedDelegate OnItemAdded;
	
protected:
	virtual void BeginPlay() override;
	TMap<AVVItemBase*, FIntPoint> AllItems;
	
};
