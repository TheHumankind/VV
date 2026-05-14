// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/Player/VVPlayerCharacterBase.h"

#include "Actors/VVItemBase.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "Components/CapsuleComponent.h"
#include "Components/VVInventoryComponent.h"

AVVPlayerCharacterBase::AVVPlayerCharacterBase()
{
	PrimaryActorTick.bCanEverTick = false;
	SetupInputParams();
	
}

void AVVPlayerCharacterBase::BeginPlay()
{
	Super::BeginPlay();

	
	if (APlayerController* LocalPlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0))
	{
		PlayerControllerRef = LocalPlayerController;
	}

	InventoryComponent->Items.SetNum(InventoryComponent->Columns * InventoryComponent->Rows);
}

// This function setup default behavior for spring arm, camera and movement components
void AVVPlayerCharacterBase::SetupInputParams()
{
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>("MainCameraSpringArm");
	CameraComponent = CreateDefaultSubobject<UCameraComponent>("MainCameraComponent");
	SpringArmComponent->SetupAttachment(GetRootComponent());
	CameraComponent->SetupAttachment(SpringArmComponent);

	SpringArmComponent->bUsePawnControlRotation = true;
	SpringArmComponent->bInheritPitch = true;
	SpringArmComponent->bInheritYaw = true;
	SpringArmComponent->bInheritRoll = false;
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCapsuleComponent()->OnComponentBeginOverlap.AddDynamic(this, &AVVPlayerCharacterBase::OnBeginOverlap);
}

void AVVPlayerCharacterBase::OnBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult & SweepResult)
{
	ItemToAdd = OtherActor;
	
	AVVItemBase* Item = Cast<AVVItemBase>(OtherActor);

	if (Item)
	{
		bool Result = InventoryComponent->TryAddItem(Item);
		if (Result)
		{
			Item->Destroy();
		}
	}
}

