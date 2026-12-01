// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UW_Base.h"
#include "UW_Generador.generated.h"

class AGenerador;
class UButton;
class UImage;

/**
 * 
 */
UCLASS()
class CASTORDEFENSE_API UUW_Generador : public UUW_Base
{
	GENERATED_BODY()

protected:
	
	UPROPERTY()
	AGenerador* GeneradorObjetivo;

	UPROPERTY(EditDefaultsOnly, Category = "Municiones")
	TMap<FName, UTexture2D*> IconosDeMuniciones;

	// Referencias a los botones del Widget Blueprint
	UPROPERTY(meta = (BindWidget))
	UButton* BT_MBalas;

	UPROPERTY(meta = (BindWidget))
	UButton* BT_MEnergia;

	UPROPERTY(meta = (BindWidget))
	UButton* BT_Salir;

	//Permite Vincular Botones
	virtual void NativeConstruct() override;

	UFUNCTION()
	void OnBT_MBalasClicked();

	UFUNCTION()
	void OnBT_MEnergiaClicked();

	UFUNCTION()
	void OnBT_SalirClicked();

public:

	// Asignar el generador que controlará esta interfaz
	UFUNCTION(BlueprintCallable, Category = "Generador")
	void AsignarGenerador(AGenerador* Generador);

	UFUNCTION(BlueprintCallable, Category = "Generador")
	void LimpiarGenerador();
	
};
