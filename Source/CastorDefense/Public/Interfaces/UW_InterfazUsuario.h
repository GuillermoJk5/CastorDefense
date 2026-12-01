// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UW_Base.h"
#include "UW_InterfazUsuario.generated.h"

class ACajaMunicion;
class UImage;

/**
 * 
 */
UCLASS()
class CASTORDEFENSE_API UUW_InterfazUsuario : public UUW_Base
{
	GENERATED_BODY()
	
public:

	UFUNCTION()
	void ActualizarEnergia(float Energia, float EnergiaMax);

	UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
	void ActualizarBarraDeEnergia(float EnergiaActualizada);

	UFUNCTION()
	void ActualizarInventario(TArray<ACajaMunicion*> Cinturon);

	UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
	void ActualizarBarraDeInventario(bool Validdo, int Index, UTexture2D* Icono);

	virtual void OnWidgetShown_Implementation() override;
};
