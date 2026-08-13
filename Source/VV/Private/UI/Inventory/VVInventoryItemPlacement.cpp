// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/VVInventoryItemPlacement.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/Border.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/SizeBox.h"

void UVVInventoryItemPlacement::SetSizeBoxSize(const FIntPoint& ItemDimensions, const float& TileSize)
{	
	FVector2D NewSize = FVector2D(ItemDimensions.X * TileSize, ItemDimensions.Y * TileSize);
	SizeBox->SetWidthOverride(NewSize.X);
	SizeBox->SetHeightOverride(NewSize.Y);
}

void UVVInventoryItemPlacement::SetItemPosition(const FVector2D& NewPosition)
{
	WidgetAsSlot->SetPosition(NewPosition);
}

void UVVInventoryItemPlacement::NativeConstruct()
{
	Super::NativeConstruct();
	WidgetAsSlot = UWidgetLayoutLibrary::SlotAsCanvasSlot(this);
}

