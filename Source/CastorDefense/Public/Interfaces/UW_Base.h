// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UW_Base.generated.h"

class AHUDController;
/**
 * 
 */
UCLASS()
class CASTORDEFENSE_API UUW_Base : public UUserWidget
{
	GENERATED_BODY()
	
public:

	//UFUNCTION(BlueprintNativeEvent, Category = "Widget")
	//void OnWidgetShown();

	UFUNCTION()
	virtual void OnWidgetShown();

//	UFUNCTION(BlueprintNativeEvent, Category = "Widget")
//	void OnWidgetHidden();

//	UFUNCTION(BlueprintNativeEvent, Category = "Widget")
//	void RefreshWidget();

protected:

	UPROPERTY()
	AHUDController* HUD;
	
};