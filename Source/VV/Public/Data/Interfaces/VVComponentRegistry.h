// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "VVComponentRegistry.generated.h"

UINTERFACE(Blueprintable, BlueprintType)
class UVVComponentRegistry : public UInterface
{
	GENERATED_BODY()
};

// This interface contains functions that allows accesses to actors or characters components.
// Returning a nullptr is a default behavior.
class VV_API IVVComponentRegistry
{
	GENERATED_BODY()

public:
	UFUNCTION()
	virtual UVVInventoryComponent* GetInventoryComponent();
};
