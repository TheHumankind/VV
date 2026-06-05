// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/VVInventoryWidgetBase.h"

#include "Blueprint/DragDropOperation.h"
#include "Characters/Player/VVPlayerCharacterBase.h"
#include "Components/VVInventoryComponent.h"
#include "Data/Structs/VVItemDataStruct.h"
#include "Player/VVPlayerControllerBase.h"
#include "UI/Inventory/VVItemWidgetBase.h"

FReply UVVInventoryWidgetBase::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return FReply::Handled();
}

bool UVVInventoryWidgetBase::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
	UDragDropOperation* InOperation)
{
	bool OnDropResult = false;
	AVVPlayerControllerBase* PlayerController = Cast<AVVPlayerControllerBase>(GetOwningPlayer());
	if (!PlayerController) return OnDropResult;
	APawn* PlayerPawn = PlayerController->GetPawn();
	if (!PlayerPawn) return OnDropResult;
	UVVItemWidgetBase* ItemWidget = Cast<UVVItemWidgetBase>(InOperation->Payload);
	if (!ItemWidget) return OnDropResult;
	IVVComponentRegistry* ComponentRegistry = Cast<IVVComponentRegistry>(PlayerPawn);
	if (!ComponentRegistry) return OnDropResult;
	
	FVector SpawnLocation = PlayerPawn->GetActorLocation() + PlayerPawn->GetActorForwardVector() * 250;
	FRotator SpawnRotation = FRotator(0, 0, 0);
	FActorSpawnParameters SpawnParameters;

	
	OnDropResult = ComponentRegistry->GetInventoryComponent()->RemoveItem(ItemWidget->GetWidgetItemData());
	if (OnDropResult) ItemWidget->RemoveRotateBinding(PlayerController);
	GetWorld()->SpawnActor<AVVItemBase>(ItemWidget->GetWidgetItemData()->GetDynamicData()->ItemStaticClass, SpawnLocation, SpawnRotation, SpawnParameters);
	return OnDropResult;
}

void UVVInventoryWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();
}
