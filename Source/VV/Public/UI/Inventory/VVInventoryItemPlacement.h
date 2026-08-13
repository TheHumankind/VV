// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "VVInventoryItemPlacement.generated.h"

class UCanvasPanelSlot;
class UBorder;
class USizeBox;
class UCanvasPanel;
/**
 * 
 */
UCLASS()
class VV_API UVVInventoryItemPlacement : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetSizeBoxSize(const FIntPoint& ItemDimensions, const float& TileSize);
	void SetItemPosition(const FVector2D& NewPosition);
	
protected:
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "UI")
	UCanvasPanel* CanvasPanel;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "UI")
	USizeBox* SizeBox;	

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "UI")
	UBorder* Border;

	void NativeConstruct() override;

private:
	UCanvasPanelSlot* WidgetAsSlot;
};
