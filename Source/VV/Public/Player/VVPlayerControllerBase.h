// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "VVPlayerControllerBase.generated.h"

class UEnhancedInputLocalPlayerSubsystem;
DECLARE_MULTICAST_DELEGATE(FOnInventoryOpenDelegate);
DECLARE_MULTICAST_DELEGATE(FOnRotateInventoryItem)

class UMovementComponent;
class UInputMappingContext;
class UInputAction;
class AVVHUDBase;

UCLASS()
class VV_API AVVPlayerControllerBase : public APlayerController
{
	GENERATED_BODY()

public:
	AVVPlayerControllerBase();
	
	FOnInventoryOpenDelegate OnInventoryOpen;
	FOnRotateInventoryItem OnRotateInventoryItem;
protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	//Input Mapping Context
	UPROPERTY(EditDefaultsOnly, Category = "Input | Mapping")
	TObjectPtr<UInputMappingContext> DefaultInputMapping;
	UPROPERTY(EditDefaultsOnly, Category = "Input | Mapping")
	TObjectPtr<UInputMappingContext> InventoryInputMapping;

	//Input Actions Events 
	UPROPERTY(EditDefaultsOnly, Category = "Input | Actions")
	TObjectPtr<UInputAction> MoveAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input | Actions")
	TObjectPtr<UInputAction> LookAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input | Actions")
	TObjectPtr<UInputAction> ToggleInventoryAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input | Actions")
	TObjectPtr<UInputAction> RotateInventoryItemAction;

private:
		AVVHUDBase* HUDWidget;
		UEnhancedInputLocalPlayerSubsystem* Subsystem;
	
		void CacheEssentialVariables();
	
		// Input Actions Functions
		void Move(const FInputActionValue& ActionValue);
		void Look(const FInputActionValue& ActionValue);
		void ToggleInventory(const FInputActionValue& ActionValue);
		void RotateInventoryItem(const FInputActionValue& ActionValue);
		
};
