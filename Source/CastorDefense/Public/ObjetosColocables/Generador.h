// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include <TiposDeDatosComunes/Enum/TipoMunicion.h>
#include <TiposDeDatosComunes/Enum/TamanyoMunicion.h>
#include "CoreMinimal.h"
#include "ObjetosColocables/ObjetoColocable.h"
#include "Generador.generated.h"


class UAC_GeneradorMunicion;
class AHUDController;
class UImage;

/**
 * 
 */
UCLASS()
class CASTORDEFENSE_API AGenerador : public AObjetoColocable
{
	GENERATED_BODY()

protected:

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:

	AGenerador();

	virtual void Interactuar();

	UFUNCTION()
	void FabricarMunicion(ETipoMunicion Tipo, ETamanyoMunicion Tamanyo, UTexture2D* Icono);

	UPROPERTY()
	AHUDController* HUD;
};
