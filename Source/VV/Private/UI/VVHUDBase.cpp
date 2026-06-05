// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/VVHUDBase.h"

#include "Blueprint/UserWidget.h"
#include "UI/Inventory/VVInventoryGridWidgetBase.h"

void AVVHUDBase::BeginPlay()
{
	Super::BeginPlay();
	CacheInitialData();
	CreateInventoryWidget();
}

//This function store initial data
void AVVHUDBase::CacheInitialData()
{
	PlayerControllerRef = GetOwningPlayerController();
}

//Function creates an inventory widget and bind it to owning player
void AVVHUDBase::CreateInventoryWidget()
{
	if (InventoryWidgetClass && PlayerControllerRef)
	{
		InventoryWidget = CreateWidget(GetWorld(), InventoryWidgetClass);
		InventoryWidget->SetOwningPlayer(PlayerControllerRef);
		InventoryWidget->AddToViewport();
		InventoryWidget->SetVisibility(ESlateVisibility::Hidden);
	}
}

//This function is used to open/close widget from players screen
bool AVVHUDBase::ToggleInventory()
{
	if (InventoryWidget->GetVisibility() == ESlateVisibility::Hidden)
	{
		InventoryWidget->SetVisibility(ESlateVisibility::Visible);
		PlayerControllerRef->SetInputMode(FInputModeGameAndUI());
		PlayerControllerRef->SetShowMouseCursor(true);
		IsInventoryOpened = true;
	}
	else
	{
		InventoryWidget->SetVisibility(ESlateVisibility::Hidden);
		PlayerControllerRef->SetInputMode(FInputModeGameOnly());
		PlayerControllerRef->SetShowMouseCursor(false);
		IsInventoryOpened = false;
	}
	return IsInventoryOpened;
}

