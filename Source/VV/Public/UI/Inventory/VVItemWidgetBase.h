// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "VVItemWidgetBase.generated.h"

class AVVPlayerControllerBase;
class UInventoryItemData;
struct FItemDataStruct;
class AVVItemBase;
class AVVPlayerCharacterBase;
class UImage;
class UBorder;
class USizeBox;
class UCanvasPanel;
/**
 * 
 */
UCLASS()
class VV_API UVVItemWidgetBase : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetItemSize(FVector2D NewSize);
	void SetWidgetItemData(UInventoryItemData* NewItemData);
	void SetItemWidgetImage(UMaterialInterface* MaterialInterface);
	UInventoryItemData* GetWidgetItemData();
	void SetIsDragged(bool NewDraggedValue);
	bool GetIsDragged();
	void SetupRotateBinding(AVVPlayerControllerBase* PlayerController);
	void RotateItem();
	bool RemoveRotateBinding(AVVPlayerControllerBase* PlayerController);
	FIntPoint GetCurrentWidgetDimensions();
	FDelegateHandle GetRotateHandle();
	
protected:
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "UI")
	UCanvasPanel* CanvasPanel;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "UI")
	USizeBox* SizeBox;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "UI")
	UBorder* Border;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "UI")
	UImage* ItemImage;

	virtual void NativeConstruct() override;
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseButtonDown( const FGeometry& InGeometry, const FPointerEvent& InMouseEvent );
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;
private:
	bool IsDragged = false;
	bool IsTurned = false;
	FLinearColor BorderDefaultColor = FLinearColor(0.0f, 0.0f, 0.0f, 0.4f);
	FLinearColor BorderHoverColor = FLinearColor(0.4f, 0.4f, 0.7f, 0.8f);
	FVector2D ItemSize;
	UInventoryItemData* ItemData;
	FSlateBrush* SlateBrush;
	FDelegateHandle OnRotateHandle;
	UDragDropOperation* DragDropOperation;
	FIntPoint CurrentDimensions;
	int32 TileSize;
	
};
