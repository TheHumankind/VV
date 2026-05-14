// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "VVItemWidgetBase.generated.h"

class AVVItemBase;
class AVVPlayerCharacterBase;
class UImage;
class UBorder;
class USizeBox;
class UCanvasPanel;
/**
 * 
 */
UCLASS()
class VV_API UVVItemWidgetBase : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "UI")
	UCanvasPanel* CanvasPanel;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "UI")
	USizeBox* SizeBox;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "UI")
	UBorder* Border;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "UI")
	UImage* ItemImage;

	FVector2D ItemSize;

	AVVPlayerCharacterBase* CharacterRef;

	void Refresh(AActor* ItemToAdd);

	virtual void NativeConstruct() override;
};
