// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/VVCharacterBase.h"
#include "VVPlayerCharacterBase.generated.h"

class UUserWidget;
class UCameraComponent;
class USpringArmComponent;

UCLASS()
class VV_API AVVPlayerCharacterBase : public AVVCharacterBase
{
	GENERATED_BODY()

public:
	AVVPlayerCharacterBase();
	void ToggleInventory();
	AActor* ItemToAdd;
private:

	UPROPERTY(EditAnywhere)
	USpringArmComponent* SpringArmComponent;
	UPROPERTY(EditAnywhere)
	UCameraComponent* CameraComponent;
	
protected:
	virtual void BeginPlay() override;
	void SetupInputParams();
	APlayerController* PlayerControllerRef;


	UFUNCTION()
	void OnBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult & SweepResult	
	);
};
