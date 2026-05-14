// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/VVItemWidgetBase.h"

#include "Actors/VVItemBase.h"
#include "Kismet/GameplayStatics.h"
#include "Characters/Player/VVPlayerCharacterBase.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"
#include "Components/SizeBox.h"
#include "Components/VVInventoryComponent.h"
#include "Blueprint/WidgetLayoutLibrary.h"

void UVVItemWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();
	CharacterRef = Cast<AVVPlayerCharacterBase>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	if (CharacterRef)
	{
		Refresh(CharacterRef->ItemToAdd);
	}
}

void UVVItemWidgetBase::Refresh(AActor* ItemToAdd)
{
	AVVItemBase* ItemBase = Cast<AVVItemBase>(ItemToAdd);
	ItemImage->SetBrushFromMaterial(ItemBase->GetItemIcon());
	ItemSize = FVector2D(
		ItemBase->GetItemDimensions().X * CharacterRef->GetInventoryComponent()->TileSize,
		ItemBase->GetItemDimensions().Y * CharacterRef->GetInventoryComponent()->TileSize
	);

	SizeBox->SetWidthOverride(ItemSize.X);
	SizeBox->SetHeightOverride(ItemSize.Y);

	UCanvasPanelSlot* ImageCanvasSlot = UWidgetLayoutLibrary::SlotAsCanvasSlot(ItemImage);
	ImageCanvasSlot->SetSize(ItemSize);
	
}

