// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "HUDController.generated.h"

class UUW_Base;
class AGenerador;
class UUW_Inventario;
class UUW_InterfazUsuario;
class UUW_Generador;

UCLASS()
class CASTORDEFENSE_API AHUDController : public AHUD
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AHUDController();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//Lista De WBP
	UPROPERTY(EditDefaultsOnly, Category = "Widget Manager")
	TMap<FName, TSubclassOf<UUW_Base>> WidgetClasses;

	//Instancias
	UPROPERTY(Transient)
	TMap<FName, UUW_Base*> WidgetInstances;

	UPROPERTY()
	UUW_Inventario* MenuInventario;

	UPROPERTY()
	UUW_InterfazUsuario* MenuInterfazUsuario;

	UPROPERTY()
	UUW_Generador* MenuGenerador;


public:	  

	UFUNCTION(BlueprintCallable, Category = "Widget Manager")
	UUW_Base* GenerateWidget(FName WidgetName);

	UFUNCTION(BlueprintCallable, Category = "Widget Manager")
	UUW_Base* GetWidget(FName WidgetName);
	
	UFUNCTION()
	void AlternarWidget(UUW_Base* Widget);

	UFUNCTION()
	void BorrarInstancia(UUW_Base* Widget);

	//Interfaz
	UFUNCTION(BlueprintCallable, Category = "Widget Manager")
	void ActualizarEnergia(float Energia, float EnergiaMax);

	UFUNCTION(BlueprintCallable, Category = "Widget Manager")
	void ActualizarCinturon(TArray<ACajaMunicion*> Cinturon);

	//Generador
	UFUNCTION()
	void AbrirMenuGenerador(AGenerador* GeneradorObjetivo);

	UFUNCTION()
	void AbrirMenuInventario(TMap<ETipoDeLoot, int> InventarioLoot);

	UFUNCTION()
	void ActualizarMenuInventario(TMap<ETipoDeLoot, int> InventarioLoot);
};
