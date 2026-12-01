// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TiposDeDatosComunes/Enum/TipoMunicion.h"
#include "TiposDeDatosComunes/Enum/TamanyoMunicion.h"
#include "CajaMunicion.generated.h"

class UImage;

UCLASS()
class CASTORDEFENSE_API ACajaMunicion : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACajaMunicion();

	ACajaMunicion(ETipoMunicion TipoMunicion,ETamanyoMunicion TamanyoMunicion, UTexture2D* Icono);

	UFUNCTION(Category = "Getter")
	ETipoMunicion GetTipoMunicion();

	UFUNCTION(Category = "Setter")
	ACajaMunicion* SetTipoMunicion(ETipoMunicion InTipoMunicion);

	UFUNCTION(Category = "Getter")
	ETamanyoMunicion GetTamanyoMunicion();

	UFUNCTION(Category = "Setter")
	ACajaMunicion* SetTamanyoMunicion(ETamanyoMunicion InTamanyoMunicion);

	UFUNCTION(Category = "Getter")
	UTexture2D* GetIcono();

	UFUNCTION(Category = "Setter")
	ACajaMunicion* SetIcono(UTexture2D* InIcono);

	//FALTA emparentar, ya que la funcionalidad es mas del blueprint que de c++
	//UFUNCTION(BlueprintImplementableEvent, Category = "Visual")
	//void GenerarTipoMunicion();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:

	UPROPERTY()
	ETipoMunicion TipoMunicion;
	
	UPROPERTY()
	ETamanyoMunicion TamanyoMunicion;

	UPROPERTY()
	UTexture2D* Icono;
};
