// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/Structs/VVItemDataStruct.h"

void UInventoryItemData::SetDynamicData(FItemDataStruct* NewItemDynamicData)
{
	 ItemDynamicData = NewItemDynamicData;
}

void UInventoryItemData::SetStaticData(UVVItemDataAsset* NewItemStaticData)
{
	ItemStaticData = NewItemStaticData;
}

FItemDataStruct* UInventoryItemData::GetDynamicData()
{
	return ItemDynamicData;
}

UVVItemDataAsset* UInventoryItemData::GetStaticData()
{
	return ItemStaticData;
}
