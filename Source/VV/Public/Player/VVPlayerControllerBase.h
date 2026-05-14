// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "VVPlayerControllerBase.generated.h"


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

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	//Input Mapping Context
	UPROPERTY(EditDefaultsOnly, Category = "Input | Mapping")
	TObjectPtr<UInputMappingContext> DefaultInputMapping;

	//Input Actions Events 
	UPROPERTY(EditDefaultsOnly, Category = "Input | Actions")
	TObjectPtr<UInputAction> MoveAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input | Actions")
	TObjectPtr<UInputAction> LookAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input | Actions")
	TObjectPtr<UInputAction> ToggleInventoryAction;

private:
		AVVHUDBase* HUDWidget;
	
		void CacheEssentialVariables();
	
		// Input Actions Functions
		void Move(const FInputActionValue& ActionValue);
		void Look(const FInputActionValue& ActionValue);
		void ToggleInventory(const FInputActionValue& ActionValue);
		
};
