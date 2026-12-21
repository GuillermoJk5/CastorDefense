// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "UW_SlotInventario.generated.h"

class UImage;
class UTextBlock;
class UTexture2D;


/**
 * 
 */
UCLASS()
class CASTORDEFENSE_API UUW_SlotInventario : public UUserWidget, public IUserObjectListEntry
{
    GENERATED_BODY()

protected:

    // Referencias a los elementos visuales de WB_SlotInventario
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UImage> Imagen;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> Cantidad;

public:

    // Se ejecuta automáticamente cuando el TileView asigna un elemento al slot
    virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;
};

