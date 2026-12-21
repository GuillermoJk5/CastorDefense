// Fill out your copyright notice in the Description page of Project Settings.

#include "Interfaces/UW_SlotInventario.h"
#include "Components/Image.h"
#include "Engine/Texture2D.h"
#include "Components/TextBlock.h"
#include "Interfaces/InventarioSlotItem.h"


void UUW_SlotInventario::NativeOnListItemObjectSet(UObject* ListItemObject)
{
    IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);

    // Convertimos el objeto recibido
    UInventarioSlotItem* Item =Cast<UInventarioSlotItem>(ListItemObject);

    if (!Item)
        return;

    // Asignamos la imagen
    if (Imagen)
    {
        Imagen->SetBrushFromTexture(Item->Icono);
    }

    // Asignamos la cantidad
    if (Cantidad)
    {
        Cantidad->SetText(
            FText::AsNumber(Item->Cantidad)
        );
    }
}
