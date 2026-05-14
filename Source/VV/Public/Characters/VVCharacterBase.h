// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/Interfaces/VVComponentRegistry.h"
#include "GameFramework/Character.h"
#include "VVCharacterBase.generated.h"

class UVVInventoryComponent;

UCLASS()
class VV_API AVVCharacterBase : public ACharacter, public IVVComponentRegistry
{
	GENERATED_BODY()

public:
	AVVCharacterBase();

	virtual UVVInventoryComponent* GetInventoryComponent() override;

protected:
	UPROPERTY(EditAnywhere)
	UVVInventoryComponent* InventoryComponent;
	
	
};
