// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/VVInventoryComponent.h"

#include "Actors/VVItemBase.h"
#include "Data/Structs/VVItemDataStruct.h"
#include "Kismet/GameplayStatics.h"


UVVInventoryComponent::UVVInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UVVInventoryComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UVVInventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                          FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

//Iterating throw inventory "slots".
//Each slot making check for availability by IsRoomAvailable function.
bool UVVInventoryComponent::TryAddItem(AVVItemBase* ItemToAdd)
{
	if (ItemToAdd)
	{
		FItemDataStruct* ItemDataStruct = new FItemDataStruct(ItemToAdd->GetClass(), ItemToAdd->GetStuckAmount());
		UInventoryItemData* ItemInstance = NewObject<UInventoryItemData>(this);

		ItemInstance->SetDynamicData(ItemDataStruct);
		ItemInstance->SetStaticData(ItemToAdd->GetItemDataAsset());
		
		for (int32 i = 0; i < Items.Num(); i++)
		{
			if (IsRoomAvailable(ItemInstance, i))
			{
				AddItemAt(ItemInstance, i);
				return true;
			}
		}
		return false;
	}
	return false;
}

// Start checking "square" in "Items" for a valid space to place an object.
bool UVVInventoryComponent::IsRoomAvailable(UInventoryItemData* ItemToAdd, int32 TopLeftIndex)
{
	FIntPoint Dimensions = ItemToAdd->GetStaticData()->ItemInventoryDimensions;
	FIntPoint Tile = IndexToTile(TopLeftIndex);
	
	for (int32 i = Tile.X; i <= Tile.X + Dimensions.X - 1; i++) {
		for (int32 j = Tile.Y; j<= Tile.Y + Dimensions.Y - 1; j++)
		{
			if (IsTileValid(FIntPoint(i, j)))
			{
				int32 Index = TileToIndex(FIntPoint(i, j));

				if (GetResultAtIndex(Index))
				{
					if (GetItemAtIndex(Index))
					{
						return false;
					}
				}
				else
				{
					return false;
				}
			} else
			{
				return false;
			}
		}
	}
	return true;
}

// Basically, this function converts an array index (of Items array) passed by TryAddItem into 2-dimensional space
FIntPoint UVVInventoryComponent::IndexToTile(int32 Index)
{
	return FIntPoint(Index % Columns, Index / Columns);
}

// Does opposite to IndexToTile function
int32 UVVInventoryComponent::TileToIndex(FIntPoint Tile)
{
	int32 Index = Tile.X + Tile.Y * Columns;
	return  Index;
}

// This function make sure that we are in the Items array's range
bool UVVInventoryComponent::IsTileValid(FIntPoint Tile)
{
	if (Tile.X >= 0 && Tile.Y >= 0 && Tile.X < Columns && Tile.Y < Rows)
	{
		return true;
	}
	return false;
}

// Checks is given index contains an Item
bool UVVInventoryComponent::GetResultAtIndex(int32 Index)
{
	if (Items.IsValidIndex(Index))
	{
		return true;
	}
	return false;
}

//Returns an Item at given index
UInventoryItemData* UVVInventoryComponent::GetItemAtIndex(int32 Index)
{
	if (Items.IsValidIndex(Index))
	{
		return Items[Index];
	}
	return nullptr;
}

//Add's Item into Items array if IsRoomAvailable() returns bool
void UVVInventoryComponent::AddItemAt(UInventoryItemData* ItemToAdd, int32 TopLeftIndex)
{
	FIntPoint Dimensions = ItemToAdd->GetStaticData()->ItemInventoryDimensions;
	FIntPoint Tile = IndexToTile(TopLeftIndex);
	for (int32 i = Tile.X; i <= Tile.X + Dimensions.X - 1; i++) {
		for (int32 j = Tile.Y; j<= Tile.Y + Dimensions.Y - 1; j++)
		{
			Items[TileToIndex(FIntPoint(i, j))] = ItemToAdd;
		}
	}
	ItemToAdd->GetDynamicData()->InventoryStartPosition = Tile;
	OnItemAdded.Broadcast(ItemToAdd);
}


TMap<UInventoryItemData*, FIntPoint> UVVInventoryComponent::GetAllItems()
{
	for (int32 i = 0; i < Items.Num(); i++)
	{
		if (Items[i])
		{
			if (!AllItems.Contains(Items[i]))
			{
				AllItems.Add(Items[i], IndexToTile(i));
			}	
		}
	}
	return AllItems;
}

bool UVVInventoryComponent::RemoveItem(UInventoryItemData* ItemToRemove)
{
	bool RemoveResult = false;
	if (ItemToRemove)
	{
		for (int32 i = 0; i < Items.Num(); i++)
		{
			if (ItemToRemove == Items[i])
			{
				Items[i] = nullptr;
			}
		}
		RemoveResult = true;
	}
	return RemoveResult;
}

