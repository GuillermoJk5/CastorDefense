// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TiposDeDatosComunes/Enum/TipoDeLoot.h"
#include "Loot.generated.h"

UCLASS()
class CASTORDEFENSE_API ALoot : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALoot();

	UFUNCTION(Category = "Getter")
	bool GetActivo();

	UFUNCTION(Category = "Setter")
	void SetActivo(bool InActivo);

	UFUNCTION()
	TMap<ETipoDeLoot, uint8> GetDatosDelLoot();

	UFUNCTION()
	void SetDatosDelLoot(ETipoDeLoot Tipo, uint8 Cant);

	UFUNCTION()
	void Activar(bool si);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	
	UPROPERTY()
	TMap<ETipoDeLoot,uint8> DatosDelLoot;

	UPROPERTY()
	bool Activo;
};
