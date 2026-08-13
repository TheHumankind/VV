// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include  "Data/Structs/VVInventoryDataStructs.h"

// Engine
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Data/Structs/VVItemDataStruct.h"
#include "VVInventoryGridWidgetBase.generated.h"

class UVVInventoryItemPlacement;
class AVVItemBase;
class UVVInventoryComponent;
class IVVComponentRegistry;
class UCanvasPanel;
class UBorder;
class UBackgroundBlur;
class UInventoryItemData;

UCLASS()
class VV_API UVVInventoryGridWidgetBase : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	UCanvasPanel* CanvasPanel;
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	UBorder* Border;
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	UBackgroundBlur* BackgroundBlur;
	UPROPERTY(VisibleAnywhere, meta = (BindWidget), Category = "UI")
	UVVInventoryItemPlacement* ItemInventoryPlacement;
	

	IVVComponentRegistry* CharacterRef;
	UPROPERTY()
	UVVInventoryComponent* InventoryComponent;

	int32 Columns;
	int32 Rows;
	float TileSize; 
	FLines* LinesStructData;
	TArray<FVector2D> VerticalStart;
	TArray<FVector2D> VerticalEnd;
	TArray<FVector2D> HorizontalStart;
	TArray<FVector2D> HorizontalEnd;

	UPanelSlot* PanelSlot;


	void CalculateLinesCoordinates();
	virtual void NativeConstruct() override;
	virtual void NativeOnInitialized() override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override; 
	virtual bool NativeOnDragOver(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override; 
	virtual int32 NativePaint(
		const FPaintArgs& Args,
		const FGeometry& AllottedGeometry,
		const FSlateRect& MyCullingRect,
		FSlateWindowElementList& OutDrawElements,
		int32 LayerId,
		const FWidgetStyle& InWidgetStyle,
		bool bParentEnabled) const override;
	void AddItemToInventoryGrid(UInventoryItemData* ItemToAdd);
};
