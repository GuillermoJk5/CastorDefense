// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interfaces/UW_Base.h"
#include <Components/TileView.h>
#include "TiposDeDatosComunes/Struct/FDatosLoot.h"
#include <TiposDeDatosComunes/Enum/TipoDeLoot.h>
#include "UW_Inventario.generated.h"



/**
 * 
 */
UCLASS()
class CASTORDEFENSE_API UUW_Inventario : public UUW_Base
{
	GENERATED_BODY()
	
public:

	UFUNCTION()
	void MostrarInventario(TMap<ETipoDeLoot,int> Inventario);

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TMap<ETipoDeLoot,FDatosLoot> InformacionDeLoot;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTileView> TileView;

};
