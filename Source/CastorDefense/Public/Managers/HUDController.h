// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "HUDController.generated.h"

class UUW_Base;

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

/*	//Widget que queremos crear
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUW_Base> HUDWidgetClass;

	//Instancia del Widget
	UPROPERTY(BlueprintReadOnly, Category = "HUD")
	UUW_Base* HUDWidget;
*/
	//Lista De WBP
	UPROPERTY(EditDefaultsOnly, Category = "Widget Manager")
	TMap<FName, TSubclassOf<UUW_Base>> WidgetClasses;

	//Instancias
	UPROPERTY(Transient)
	TMap<FName, UUW_Base*> WidgetInstances;

public:	  

	UFUNCTION(BlueprintCallable, Category = "Widget Manager")
	UUW_Base* GenerateWidget(FName WidgetName);

	UFUNCTION(BlueprintCallable, Category = "Widget Manager")
	void SetVisibleWidget(bool Visible,FName WidgetName);

	UFUNCTION(BlueprintCallable, Category = "Widget Manager")
	UUW_Base* GetWidget(FName WidgetName);

	UFUNCTION(BlueprintCallable, Category = "Widget Manager")
	void RemoveWidget(FName WidgetName);

	//Interfaz
	UFUNCTION(BlueprintCallable, Category = "Widget Manager")
	void ActualizarEnergia(float Energia, float EnergiaMax);

	UFUNCTION(BlueprintCallable, Category = "Widget Manager")
	void ActualizarInventario(TArray<ACajaMunicion*> Cinturon);

};
