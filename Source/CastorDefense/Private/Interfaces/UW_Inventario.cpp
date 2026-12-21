// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/UW_Inventario.h"
#include "TiposDeDatosComunes/Struct/FDatosLoot.h"
#include <Interfaces/InventarioSlotItem.h>

void UUW_Inventario::MostrarInventario(TMap<ETipoDeLoot, int> Inventario)
{
	TileView->ClearListItems();

	UInventarioSlotItem* SlotItem = NewObject<UInventarioSlotItem>(this);
	TArray<ETipoDeLoot> Loots;
	Inventario.GetKeys(Loots);
	

	for (ETipoDeLoot item : Loots)
	{

	// Introducimos toda la información en el objeto.
	SlotItem->Inicializar(*InformacionDeLoot.Find(item), *Inventario.Find(item));

	// Lo añadimos al TileView.
	TileView->AddItem(SlotItem);

	}
		
	

	
}
