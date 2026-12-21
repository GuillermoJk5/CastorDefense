// Fill out your copyright notice in the Description page of Project Settings.

#pragma once


#include <TiposDeDatosComunes/Enum/TipoDeLoot.h>
#include <TiposDeDatosComunes/Struct/FDatosLoot.h>
#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "InventarioSlotItem.generated.h"

/**
 * 
 */
UCLASS()
class CASTORDEFENSE_API UInventarioSlotItem : public UObject
{
	GENERATED_BODY()

public:

    UPROPERTY(BlueprintReadOnly)
    ETipoDeLoot TipoLoot;

    UPROPERTY(BlueprintReadOnly)
    FText Nombre;

    UPROPERTY(BlueprintReadOnly)
    UTexture2D* Icono;

    UPROPERTY(BlueprintReadOnly)
    FText Descripcion;

    UPROPERTY(BlueprintReadOnly)
    int32 Cantidad;

    void Inicializar(const FDatosLoot& Datos, int NuevaCantidad);   

    UFUNCTION()
    UTexture2D* GetIcono();
    
   
};
