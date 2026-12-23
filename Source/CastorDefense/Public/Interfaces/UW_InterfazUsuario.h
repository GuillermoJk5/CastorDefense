// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UW_Base.h"
#include "Components/ProgressBar.h"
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

	UFUNCTION()
	void ActualizarCinturon(TArray<ACajaMunicion*> Cinturon);

	virtual void OnWidgetShown() override;

protected:

	UPROPERTY(meta = (BindWidget))
	UProgressBar* PB_Energia;

	UPROPERTY(meta = (BindWidget))
	UImage* Cinturon1;

	UPROPERTY(meta = (BindWidget))
	UImage* Cinturon2;

	UPROPERTY(meta = (BindWidget))
	UImage* Cinturon3;

	UPROPERTY(meta = (BindWidget))
	UImage* Cinturon4;

	UPROPERTY()
	TArray<UImage*> HuecosCinturon;
};
