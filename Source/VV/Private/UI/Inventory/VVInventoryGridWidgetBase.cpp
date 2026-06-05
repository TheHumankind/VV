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
#include "UI/Inventory/VVItemWidgetBase.h"

void UVVInventoryGridWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();
	
}

void UVVInventoryGridWidgetBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	CharacterRef = Cast<IVVComponentRegistry>(GetOwningPlayerPawn());
	AVVPlayerControllerBase* PlayerControllerBase = Cast<AVVPlayerControllerBase>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	if (CharacterRef)
	{
		InventoryComponent =  CharacterRef->GetInventoryComponent();
		InventoryComponent->OnItemAdded.AddUObject(this, &UVVInventoryGridWidgetBase::AddItemToInventoryGrid);
		PlayerControllerBase->OnInventoryOpen.AddUObject(this, &UVVInventoryGridWidgetBase::RefreshItemInventoryPosition);
		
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

	/*
	for (int32 i = 0; i <= Columns; i++)
	{
		float XTilePosition = TileSize * i;
		LinesStructData->XLines.Add(FVector2D(XTilePosition, XTilePosition));
		LinesStructData->YLines.Add(FVector2D(0, TileSize * Rows));
	}
	
	for (int32 i = 0; i <= Rows; i++)
	{
		float YTilePosition = TileSize * i;
		LinesStructData->YLines.Add(FVector2D(YTilePosition, YTilePosition));
		LinesStructData->XLines.Add(FVector2D(0, TileSize * Columns));
	}
	*/
	
	/*
	for (int32 i = 0; i <= Columns; i++)
	{
		float XTilePosition = TileSize * i;
		LinesStructData->XLines.Add(FVector2D(XTilePosition, XTilePosition));
		LinesStructData->YLines.Add(FVector2D(0, TileSize * Rows));
	}
	
	for (int32 i = 0; i <= Rows; i++)
	{
		float YTilePosition = TileSize * i;
		LinesStructData->YLines.Add(FVector2D(YTilePosition, YTilePosition));
		LinesStructData->XLines.Add(FVector2D(0, TileSize * Columns));
	}
	
	for (const FVector2D Elements : LinesStructData->XLines)
	{
		StartX.Add(Elements.X);
		EndX.Add(Elements.Y);
	}
	
	for (const FVector2D Elements : LinesStructData->YLines)
	{
		StartY.Add(Elements.X);
		EndY.Add(Elements.Y);
	}
	*/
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

// DEPRECATED
void UVVInventoryGridWidgetBase::RefreshItemInventoryPosition()
{
	/*
	FVector2D StartCoordinates = Border->GetCachedGeometry().GetLocalPositionAtCoordinates(FVector2D(0,0));
	TArray<UWidget*> InventoryWidgets = CanvasPanel->GetAllChildren();
	TArray<UVVItemWidgetBase*> Items;
	for (UWidget* CurrentWidget : InventoryWidgets)
	{
		if (UVVItemWidgetBase* ItemWidget = Cast<UVVItemWidgetBase>())
		if (UPanelSlot* ItemWidget = Cast<UPanelSlot>(CurrentWidget))
		{
			int32 X =  ItemToAdd->DataAsset->ItemInventoryDimensions.X * InventoryComponent->TileSize + StartCoordinates.X;
			int32 Y =  ItemToAdd->DataAsset->ItemInventoryDimensions.Y * InventoryComponent->TileSize + StartCoordinates.Y;
		}
	}
	*/
}

void UVVInventoryGridWidgetBase::GenerateItemLayout()
{
	/*
	FVector2D StartCoordinates = Border->GetCachedGeometry().GetLocalPositionAtCoordinates(FVector2D(0,0));
	TArray<AVVItemBase*> Items;
	InventoryComponent->GetAllItems().GetKeys(Items);
	for (AVVItemBase* Item : Items)
	{
		APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		AVVHUDBase* HUD = Cast<AVVHUDBase>(PlayerController->GetHUD());
		UVVItemWidgetBase* ItemWidget = Cast<UVVItemWidgetBase>(CreateWidget(PlayerController, HUD->ItemWidgetClass));
		ItemWidget->SetItemSize(FVector2D(InventoryComponent->TileSize * Item->GetItemDimensions().X, InventoryComponent->TileSize * Item->GetItemDimensions().Y));
		PanelSlot = CanvasPanel->AddChild(ItemWidget);
		int32 X = InventoryComponent->GetAllItems()[Item].X * InventoryComponent->TileSize + StartCoordinates.X;
		int32 Y = InventoryComponent->GetAllItems()[Item].Y * InventoryComponent->TileSize + StartCoordinates.Y;
		Cast<UCanvasPanelSlot>(PanelSlot)->SetPosition(FVector2D(X, Y));
		Cast<UCanvasPanelSlot>(PanelSlot)->SetAutoSize(true);
	}
	*/
	/*
	FVector2D StartCoordinates = Border->GetCachedGeometry().GetLocalPositionAtCoordinates(FVector2D(0,0));
	TArray<FItemDataStruct*> Keys;
	InventoryComponent->GetAllItems().GetKeys(Keys);
	APawn* Player = Cast<APawn>(CharacterRef);
	if (AVVPlayerControllerBase* PlayerController = Cast<AVVPlayerControllerBase>(Player->GetController()))
	{
		if (AVVHUDBase* PlayerHUD = Cast<AVVHUDBase>( PlayerController->GetHUD()))
		{
			if (PlayerHUD->ItemWidgetClass)
			{
				PlayerHUD->ItemWidget = CreateWidget(GetWorld(), PlayerHUD->ItemWidgetClass);
				for (FItemDataStruct* Item : Keys)
				{
					PlayerHUD->ItemWidget->SetOwningPlayer(PlayerController);
					int32 X = InventoryComponent->GetAllItems()[Item].X * InventoryComponent->TileSize + StartCoordinates.X;
					int32 Y = InventoryComponent->GetAllItems()[Item].Y * InventoryComponent->TileSize + StartCoordinates.Y;
					
					PanelSlot = CanvasPanel->AddChild(PlayerHUD->ItemWidget);
					Cast<UCanvasPanelSlot>(PanelSlot)->SetAutoSize(true);
					Cast<UCanvasPanelSlot>(PanelSlot)->SetPosition(FVector2D(X, Y));
				}
			}
		}
	}
	*/
} 