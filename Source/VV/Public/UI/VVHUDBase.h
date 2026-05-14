// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "VVHUDBase.generated.h"

/**
 * 
 */
UCLASS()
class VV_API AVVHUDBase : public AHUD
{
	GENERATED_BODY()

public:
	void ToggleInventory();

	UPROPERTY(EditAnywhere, Category = "Player | Interface")
	TSubclassOf<UUserWidget> InventoryWidgetClass;
	UUserWidget* InventoryWidget;

	UPROPERTY(EditAnywhere, Category = "Player | Interface")
	TSubclassOf<UUserWidget> ItemWidgetClass;
	UUserWidget* ItemWidget;
	
protected:
	void BeginPlay() override;
	void CacheInitialData();
	
private:
	APlayerController* PlayerControllerRef;
	void CreateInventoryWidget(); 
};
