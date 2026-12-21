// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TiposDeDatosComunes/Enum/TipoDeLoot.h"
#include "FDatosLoot.generated.h"

class UHierarchicalInstancedStaticMeshComponent;

USTRUCT(BlueprintType)
struct FDatosLoot
{
    GENERATED_BODY()

public:

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    ETipoDeLoot TipoLoot;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString Nombre;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    UTexture2D* Icono;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString Descripcion;


   
};
