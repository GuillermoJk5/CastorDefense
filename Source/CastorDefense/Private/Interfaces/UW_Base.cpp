// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/UW_Base.h"
#include <Managers/HUDController.h>
#include <Kismet/GameplayStatics.h>

void UUW_Base::OnWidgetShown_Implementation()
{
    if (!HUD) {
        APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
        HUD = Cast<AHUDController>(PC->GetHUD());
    }
   
}
