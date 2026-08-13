// Fill out your copyright notice in the Description page of Project Settings.
#include "UI/Inventory/VVInventoryGridWidgetBase.h"

#include "Actors/VVItemBase.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Characters/VVCharacterBase.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/VVInventoryComponent.h"
#include "Data/Structs/VVItemDataStruct.h"
#include "Kismet/GameplayStatics.h"
#include "Player/VVPlayerControllerBase.h"
#include "UI/VVHUDBase.h"
#include "UI/Inventory/VVInventoryItemPlacement.h"
#include "UI/Inventory/VVItemWidgetBase.h"


void UVVInventoryGridWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();
}


void UVVInventoryGridWidgetBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	CharacterRef = Cast<IVVComponentRegistry>(GetOwningPlayerPawn());

	//Make a copy of crucial data
	AVVPlayerControllerBase* PlayerControllerBase = Cast<AVVPlayerControllerBase>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	if (CharacterRef)
	{
		InventoryComponent =  CharacterRef->GetInventoryComponent();
		InventoryComponent->OnItemAdded.AddUObject(this, &UVVInventoryGridWidgetBase::AddItemToInventoryGrid);
		
		Columns = InventoryComponent->Columns;
		Rows = InventoryComponent->Rows;
		TileSize = InventoryComponent->TileSize;
		const float GridWidth = Columns * TileSize;
		const float GridHeight = Rows * TileSize;
		
		LinesStructData = new FLines();
	
		UCanvasPanelSlot* BorderCanvasSlot = UWidgetLayoutLibrary::SlotAsCanvasSlot(Border);
		BorderCanvasSlot->SetSize(FVector2D(GridWidth, GridHeight));
		CalculateLinesCoordinates();
	}
}

//Inventory grid OnDropEvent
bool UVVInventoryGridWidgetBase::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
	UDragDropOperation* InOperation)
{
	bool OnDropResult = true;
	return OnDropResult;
}

//OnDrag item widget data update
bool UVVInventoryGridWidgetBase::NativeOnDragOver(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
	UDragDropOperation* InOperation)
{
	UVVItemWidgetBase* DraggedWidget = Cast<UVVItemWidgetBase>(InOperation->Payload);
	if (DraggedWidget)
	{
		FVector2D LocalPosition = InGeometry.AbsoluteToLocal(InDragDropEvent.GetScreenSpacePosition());
		LocalPosition.X = LocalPosition.X - (0.5f * DraggedWidget->GetCurrentWidgetDimensions().X * TileSize);
		LocalPosition.Y = LocalPosition.Y - (0.5f * DraggedWidget->GetCurrentWidgetDimensions().Y * TileSize);
		int32 InventoryGridXPoint = LocalPosition.X / InventoryComponent->TileSize;
		int32 InventoryGridYPoint = LocalPosition.Y / InventoryComponent->TileSize;
		FVector2D ItemInventoryPlacementWidgetSnapCoordinates = FVector2D(InventoryGridXPoint * TileSize, InventoryGridYPoint * TileSize);
		
		ItemInventoryPlacement->SetSizeBoxSize(DraggedWidget->GetCurrentWidgetDimensions(), InventoryComponent->TileSize);
		
		if (
			(ItemInventoryPlacementWidgetSnapCoordinates.X >= 0 && ItemInventoryPlacementWidgetSnapCoordinates.X + (DraggedWidget->GetCurrentWidgetDimensions().X * TileSize) <= (InventoryComponent->Columns) * TileSize)
			&& (ItemInventoryPlacementWidgetSnapCoordinates.Y >= 0 && ItemInventoryPlacementWidgetSnapCoordinates.Y + (DraggedWidget->GetCurrentWidgetDimensions().Y * TileSize) <= (InventoryComponent->Rows) * TileSize)
			) 
		{
			ItemInventoryPlacement->SetItemPosition(ItemInventoryPlacementWidgetSnapCoordinates);
		}
	}
	
	return Super::NativeOnDragOver(InGeometry, InDragDropEvent, InOperation);
}

// This function calculates coordinates. Those coords will be used to draw lines.
// NOTE: Probably not optimal way to do this.
void UVVInventoryGridWidgetBase::CalculateLinesCoordinates()
{
	//TODO: REFACTOR CODE BELOW
	for (int32 i = 0; i <= Columns; i++)
	{
		VerticalStart.Add(FVector2D(TileSize * i, 0));
		VerticalEnd.Add(FVector2D(TileSize * i, Rows * TileSize));
	}
	for (int32 i = 0; i <= Rows; i++)
	{
		HorizontalStart.Add(FVector2D(0, TileSize * i));
		HorizontalEnd.Add(FVector2D(Columns * TileSize, TileSize * i));
	}
	//TODO: REFACTOR CODE ABOVE
}

// Each frame drawing an inventory.
// UNSOLVED: Does line drawing by this method create a memory leak?
int32 UVVInventoryGridWidgetBase::NativePaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry,
	const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId,
	const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
	Super::NativePaint(Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle,
	                          bParentEnabled);
	
	FPaintContext PaintContext(
		AllottedGeometry,
		MyCullingRect,
		OutDrawElements,
		LayerId,
		InWidgetStyle,
		bParentEnabled);
	FLinearColor GridColor(0.8f, 0.4f, 0.4f, 0.8f);
	FVector2D StartCoordinates = Border->GetCachedGeometry().GetLocalPositionAtCoordinates(FVector2D(0,0));
	
	for (int32 i = 0; i < VerticalStart.Num(); i++)
	{
		UWidgetBlueprintLibrary::DrawLine(
			PaintContext,
			FVector2D(VerticalStart[i].X, VerticalStart[i].Y) + StartCoordinates,
				FVector2D(VerticalEnd[i].X, VerticalEnd[i].Y) + StartCoordinates,
				GridColor);
	}

	for (int32 i = 0; i < HorizontalStart.Num(); i++)
	{
		UWidgetBlueprintLibrary::DrawLine(
			PaintContext,
			FVector2D(HorizontalStart[i].X, HorizontalStart[i].Y) + StartCoordinates,
			FVector2D(HorizontalEnd[i].X, HorizontalEnd[i].Y) + StartCoordinates,
				GridColor);
	}
	
	return int32();
}


// Create widget and add item into UI. 
void UVVInventoryGridWidgetBase::AddItemToInventoryGrid(UInventoryItemData* ItemToAdd)
{
	FVector2D StartCoordinates = Border->GetCachedGeometry().GetLocalPositionAtCoordinates(FVector2D(0,0));
	
	if (AVVPlayerControllerBase* PlayerController = Cast<AVVPlayerControllerBase>(UGameplayStatics::GetPlayerController(GetWorld(), 0)))
	{
		if (AVVHUDBase* HUD = Cast<AVVHUDBase>(PlayerController->GetHUD()))
		{
			if (UVVItemWidgetBase* ItemWidget = Cast<UVVItemWidgetBase>(CreateWidget(PlayerController, HUD->ItemWidgetClass)))
			{
				ItemWidget->SetItemSize(
					FVector2D(
						InventoryComponent->TileSize * ItemToAdd->GetStaticData()->ItemInventoryDimensions.X,
						InventoryComponent->TileSize * ItemToAdd->GetStaticData()->ItemInventoryDimensions.Y
						));
				ItemWidget->SetWidgetItemData(ItemToAdd);
				ItemWidget->SetItemWidgetImage(ItemToAdd->GetStaticData()->ItemInventoryIcon);
				ItemWidget->SetupRotateBinding(PlayerController);
				
				

				int32 X =  StartCoordinates.X + ItemToAdd->GetDynamicData()->InventoryStartPosition.X * TileSize;
				int32 Y =  StartCoordinates.Y + ItemToAdd->GetDynamicData()->InventoryStartPosition.Y * TileSize;

				PanelSlot = CanvasPanel->AddChild(ItemWidget);
				Cast<UCanvasPanelSlot>(PanelSlot)->SetPosition(FVector2D(X, Y));
				Cast<UCanvasPanelSlot>(PanelSlot)->SetAutoSize(true);
			}             
		}
	}
}