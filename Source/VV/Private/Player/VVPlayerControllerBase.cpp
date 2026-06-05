// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/VVPlayerControllerBase.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Characters/Player/VVPlayerCharacterBase.h"
#include "GameFramework/MovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UI/VVHUDBase.h"

AVVPlayerControllerBase::AVVPlayerControllerBase()
{
	bShowMouseCursor = false;
}

// In BeginPlay we have registered an Enhanced Input System
void AVVPlayerControllerBase::BeginPlay()
{
	Super::BeginPlay();

	// Receive local Enhanced Input Subsystem
	Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (Subsystem)
	{
		// Register New Mapping Context (in case of BeginPlay the default one that available
		Subsystem->AddMappingContext(DefaultInputMapping, 0);
	}
	
	FInputModeGameOnly InputModeData;
	SetInputMode(InputModeData);
	CacheEssentialVariables();
}

// Setup Input Component is used for binding InputActions to appropriate functions.
void AVVPlayerControllerBase::SetupInputComponent()
{
	Super::SetupInputComponent();
	//Receive EnhancedInputComponent 
	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent);

	// Bind Actions to functions in EIC
	EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AVVPlayerControllerBase::Move);
	EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AVVPlayerControllerBase::Look);
	EnhancedInputComponent->BindAction(ToggleInventoryAction, ETriggerEvent::Started, this, &AVVPlayerControllerBase::ToggleInventory);
	EnhancedInputComponent->BindAction(RotateInventoryItemAction, ETriggerEvent::Started, this, &AVVPlayerControllerBase::RotateInventoryItem);
}

//This function is used to collect and store some essential data if needed. 
void AVVPlayerControllerBase::CacheEssentialVariables()
{
	HUDWidget = Cast<AVVHUDBase>(GetHUD());
}

void AVVPlayerControllerBase::Move(const FInputActionValue& ActionValue)
{
	FVector2D Vector2D = ActionValue.Get<FVector2D>();

	// Matrix to calculate forward direction.
	const FRotationMatrix RotMatrix(FRotator(0, GetControlRotation().Yaw, 0.f));
	const FVector AxisX = RotMatrix.GetScaledAxis(EAxis::X);
	const FVector AxisY   = RotMatrix.GetScaledAxis(EAxis::Y);
	
	if (APawn* ControlledPawn = GetPawn())
	{
		ControlledPawn->AddMovementInput(AxisX, Vector2D.Y);
		ControlledPawn->AddMovementInput(AxisY, Vector2D.X);
	}
}

// This function is for camera rotation on third person character
void AVVPlayerControllerBase::Look(const FInputActionValue& ActionValue)
{
	FVector2D Vector2D = ActionValue.Get<FVector2D>();
	AddPitchInput(Vector2D.Y);
	AddYawInput(Vector2D.X);
}

//This function toggle an inventory on players screen;
//NOTE: It's directly call function on player's HUD
void AVVPlayerControllerBase::ToggleInventory(const FInputActionValue& ActionValue)
{
	if (HUDWidget)
	{
		if (IsValid(Subsystem))
		{
			if (bool IsInventoryOpened = HUDWidget->ToggleInventory())
			{
				Subsystem->AddMappingContext(InventoryInputMapping, 1);
			}
			else
			{
				Subsystem->RemoveMappingContext(InventoryInputMapping);
			}
			OnInventoryOpen.Broadcast();
		}
	}
}

void AVVPlayerControllerBase::RotateInventoryItem(const FInputActionValue& ActionValue)
{
	OnRotateInventoryItem.Broadcast();
}
