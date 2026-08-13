// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/VVItemWidgetBase.h"

#include "Blueprint/DragDropOperation.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"
#include "Components/SizeBox.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/Border.h"
#include "Data/Structs/VVItemDataStruct.h"
#include "Player/VVPlayerControllerBase.h"

void UVVItemWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();
	SlateBrush = new FSlateBrush();
	this->SetRenderTransformPivot(FVector2D(0.5f, 0.5f));
}

void UVVItemWidgetBase::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);
	Border->SetBrushColor(BorderHoverColor);
}

void UVVItemWidgetBase::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);
	Border->SetBrushColor(BorderDefaultColor);
}

FReply UVVItemWidgetBase::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	
	return FReply::Handled().DetectDrag(TakeWidget(), EKeys::LeftMouseButton);
}

void UVVItemWidgetBase::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent,
	UDragDropOperation*& OutOperation)
{
	Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation);
	Border->SetBrushColor(BorderDefaultColor);
	DragDropOperation = NewObject<UDragDropOperation>();
	
	DragDropOperation->DefaultDragVisual = this;
	DragDropOperation->Payload = Cast<UObject>(this);
	
	if (!IsDragged) IsDragged = true;
	
	OutOperation = DragDropOperation;
	
	this->RemoveFromParent();
}

void UVVItemWidgetBase::SetItemSize(FVector2D NewSize)
{
	UCanvasPanelSlot* ImageSlot = UWidgetLayoutLibrary::SlotAsCanvasSlot(ItemImage);
	ItemSize = NewSize;
	SizeBox->SetWidthOverride(ItemSize.X);
	SizeBox->SetHeightOverride(ItemSize.Y);
	ImageSlot->SetSize(NewSize);	
}

void UVVItemWidgetBase::SetWidgetItemData(UInventoryItemData* NewItemData)
{
	if (!NewItemData) return;
	
	ItemData = NewItemData;
	CurrentDimensions = NewItemData->GetStaticData()->ItemInventoryDimensions;
	TileSize = SizeBox->GetWidthOverride() / CurrentDimensions.X;
}

void UVVItemWidgetBase::SetItemWidgetImage(UMaterialInterface* MaterialInterface)
{
	if (MaterialInterface)
	{
		ItemImage->SetBrushFromMaterial(MaterialInterface);
	}
}

UInventoryItemData* UVVItemWidgetBase::GetWidgetItemData()
{
	return  ItemData;
}

void UVVItemWidgetBase::SetIsDragged(bool NewDragValue)
{
	IsDragged = NewDragValue;
}

bool UVVItemWidgetBase::GetIsDragged()
{
	return IsDragged;
}

void UVVItemWidgetBase::SetupRotateBinding(AVVPlayerControllerBase* PlayerController)
{
	OnRotateHandle = PlayerController->OnRotateInventoryItem.AddUObject(this, &UVVItemWidgetBase::RotateItem);
}

void UVVItemWidgetBase::RotateItem()
{
	if (IsDragged)
	{
		FWidgetTransform Transform;
		if (!IsTurned)
		{
			CurrentDimensions = FIntPoint(CurrentDimensions.Y, CurrentDimensions.X);
			Transform.Angle = 90.f;
			IsTurned = true;
		}
		else
		{
			CurrentDimensions = FIntPoint(CurrentDimensions.Y, CurrentDimensions.X);
			Transform.Angle = 0.f;
			IsTurned = false;
			
		}
		this->SetRenderTransform(Transform);
	}
}

FDelegateHandle UVVItemWidgetBase::GetRotateHandle()
{
	return OnRotateHandle;
}

bool UVVItemWidgetBase::RemoveRotateBinding(AVVPlayerControllerBase* PlayerController)
{
	const bool RemovalResult = PlayerController->OnRotateInventoryItem.Remove(OnRotateHandle);
	if (RemovalResult) OnRotateHandle = FDelegateHandle();
	return RemovalResult;
}

FIntPoint UVVItemWidgetBase::GetCurrentWidgetDimensions()
{
	return CurrentDimensions;
}

