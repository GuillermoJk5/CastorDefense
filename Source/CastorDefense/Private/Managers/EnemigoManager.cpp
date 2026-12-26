// Fill out your copyright notice in the Description page of Project Settings.


#include "Managers/EnemigoManager.h"
#include "Managers/MundoManager.h"
#include "Managers/ZonaManager.h"
#include "Mapa/Nucleo.h"
#include "Enemigo/Enemigo.h"
#include "Mapa/Zonas/Zona.h"
#include "Enemigo/AIEnemigoController.h"
#include "ClaseDeUtilidades.h"
#include "Enemigo/Loot/Loot.h"
 
#include "TiposDeDatosComunes/Enum/ETipoCasillaMapa.h"
#include "TiposDeDatosComunes/Struct/FMovimientoEnemigo.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"

#include "limits"
#include "Kismet/GameplayStatics.h"
#include "Math/NumericLimits.h"
#include "Algo/AllOf.h"
#include "Engine/Engine.h"

bool UEnemigoManager::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE || WorldType == EWorldType::EditorPreview;;
}

void UEnemigoManager::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	MundoManager = InWorld.GetSubsystem<UMundoManager>();

	EnemigosGestionables = GenerarEnemigosInicioPartida();
	GenerarLootInicioPartida();
}

UMundoManager* UEnemigoManager::GetMundoManager()
{
	return this->MundoManager;
}

void UEnemigoManager::SetMundoManager(UMundoManager* InMundoManager)
{
	this->MundoManager = InMundoManager;
}


TArray<AEnemigo*> UEnemigoManager::GetEnemigosGestionables()
{
	return this->EnemigosGestionables;
}

void UEnemigoManager::SetEnemigosGestionables(TArray<AEnemigo*> InEnemigosGestionables)
{
	this->EnemigosGestionables = InEnemigosGestionables;
}

TArray<ALoot*> UEnemigoManager::GetLootDisponible()
{
	return this->LootDisponible;
}

ALoot* UEnemigoManager::GetOneLootDisponible()
{
	return LootDisponible.Pop();
}

void UEnemigoManager::SetOneLootDisponible(ALoot* Loot)
{
	LootDisponible.Add(Loot);
}

void UEnemigoManager::SetLootDisponible(TArray<ALoot*> InLootDisponible)
{
	LootDisponible = InLootDisponible;
}

bool UEnemigoManager::ActivarEnemigo(AZona* Zona, FDatosCasillas CasillaSpawn)
{

	ANucleo* Nucleo = Cast<ANucleo>(UGameplayStatics::GetActorOfClass(GetWorld(), ANucleo::StaticClass()));

	if (Nucleo)
	{
		TArray<FDatosCasillas> Ruta = CalcularCaminoASeguir(FVector2D(Nucleo->GetActorLocation().Y, Nucleo->GetActorLocation().X), Zona, CasillaSpawn);

		//Comprueba que la ruta tiene la casilla objetivo

		if (Ruta.ContainsByPredicate([](const FDatosCasillas Elemento) 
			{
				return Elemento.Tipo == ETipoCasilla::Objetivo;
			})
		){
			PosicionarEnemigo(Ruta, CasillaSpawn, Zona);
			return true;
		}
		else {
			return false;
		}
		
	}
	return false;

}

TArray<FDatosCasillas> UEnemigoManager::CalcularCaminoASeguir(FVector2D CoordenadasObjetivo, AZona* ZonaSpawn, FDatosCasillas DatosCasillaActual)
{
	TMap<FDatosCasillas,FDatosCasillas>CaminoFin;
	
	TArray<FMovimientoEnemigo> CaminosPosibles;
	CaminosPosibles.Add(FMovimientoEnemigo(0, 0, 0, DatosCasillaActual, DatosCasillaActual, ZonaSpawn));
	FMovimientoEnemigo STConFMenor (0,0, std::numeric_limits<int>::max(),DatosCasillaActual,FDatosCasillas(),ZonaSpawn);
	
	while (
		FVector2D(
			FVector2D(STConFMenor.CasillaActual.GridPosition * MundoManager->GetTamanyoCasilla() + FVector2D(STConFMenor.ZonaPerteneciente->GetActorLocation().Y, STConFMenor.ZonaPerteneciente->GetActorLocation().X)).Y,
			FVector2D(STConFMenor.CasillaActual.GridPosition * MundoManager->GetTamanyoCasilla() + FVector2D(STConFMenor.ZonaPerteneciente->GetActorLocation().Y, STConFMenor.ZonaPerteneciente->GetActorLocation().X)).X
		)
		!=
		CoordenadasObjetivo
		&&
		CaminosPosibles.Num() > 0) {

		for (FMovimientoEnemigo item : CaminosPosibles) {

			FVector2D NuevaCoordenada = item.CasillaActual.GridPosition * MundoManager->GetTamanyoCasilla() + FVector2D(STConFMenor.ZonaPerteneciente->GetActorLocation().Y, STConFMenor.ZonaPerteneciente->GetActorLocation().X);

			
			item.DistanciaAlObjetivo = FMath::TruncToInt(FMath::Abs(NuevaCoordenada.X - CoordenadasObjetivo.X) + FMath::Abs(NuevaCoordenada.Y - CoordenadasObjetivo.Y));
			item.CosteMovimiento = (item.CantidadRecorrida + item.DistanciaAlObjetivo);

			if (item.CosteMovimiento < STConFMenor.CosteMovimiento) {
				STConFMenor = item;
			}
		}

		CaminoFin.Add(STConFMenor.CasillaActual, STConFMenor.CasillaAnterior);

		if ((CaminoFin.IsEmpty()) || !(STConFMenor.CasillaAnterior.Tipo == ETipoCasilla::Puente && STConFMenor.CasillaActual.Tipo == ETipoCasilla::Puente)) {

			//CaminoFin.Add(STConFMenor.CasillaActual, STConFMenor.CasillaAnterior);
			STConFMenor.CantidadRecorrida++;
		}
		else {
			/*
			* SI QUISIERAMOS PUENTES NO LINEALES
				FDatosCasillas PuenteActual(
				STConFMenor.CasillaAnterior.IndexLocal + 4, 
				STConFMenor.CasillaAnterior.Tipo,
				FVector2D(
					STConFMenor.CasillaAnterior.GridPosition 
					+ 
					FVector2D(
						(
						FVector2D(STConFMenor.CasillaActual.HIDuenyo->GetOwner<AZona>()->GetActorLocation().Y
								,STConFMenor.CasillaActual.HIDuenyo->GetOwner<AZona>()->GetActorLocation().X)
						- FVector2D(STConFMenor.CasillaAnterior.HIDuenyo->GetOwner<AZona>()->GetActorLocation().Y
								,STConFMenor.CasillaAnterior.HIDuenyo->GetOwner<AZona>()->GetActorLocation().X))).GetSafeNormal()),
						
				STConFMenor.CasillaAnterior.HIDuenyo, 
				false,
				nullptr);

			//SemiPuente 1
			CaminoFin.Add(PuenteActual, STConFMenor.CasillaAnterior);

			FDatosCasillas PuenteAnterior = PuenteActual;

			PuenteActual.IndexLocal = STConFMenor.CasillaActual.IndexLocal + 4;
			PuenteActual.Tipo = STConFMenor.CasillaAnterior.Tipo;
			PuenteActual.GridPosition = FVector2D(STConFMenor.CasillaActual.GridPosition +

				FVector2D(
					(
					FVector2D(STConFMenor.CasillaAnterior.HIDuenyo->GetOwner<AZona>()->GetActorLocation().Y
							,STConFMenor.CasillaAnterior.HIDuenyo->GetOwner<AZona>()->GetActorLocation().X)
					- FVector2D(STConFMenor.CasillaActual.HIDuenyo->GetOwner<AZona>()->GetActorLocation().Y
							,STConFMenor.CasillaActual.HIDuenyo->GetOwner<AZona>()->GetActorLocation().X))).GetSafeNormal());
			
			
			PuenteActual.HIDuenyo = STConFMenor.CasillaActual.HIDuenyo;
			
			//SemiPuente2
			CaminoFin.Add(PuenteActual,PuenteAnterior );

			//Puente2
			CaminoFin.Add(STConFMenor.CasillaActual, PuenteActual);
			*/

			STConFMenor.CantidadRecorrida += 3; 
		}
		// Valorar Filtrar por predicado CaminosPosibles.FilterByPredicate()

		CaminosPosibles.RemoveAll([STConFMenor](const FMovimientoEnemigo& CaminoPosible) {
			return CaminoPosible.CasillaActual.IndexLocal == STConFMenor.CasillaActual.IndexLocal
				&& CaminoPosible.CasillaActual.HIDuenyo == STConFMenor.CasillaActual.HIDuenyo;
		});
		/*for(const FMovimientoEnemigo CaminoPosible : CaminosPosibles){
			if(
				CaminoPosible.CasillaActual.IndexLocal == STConFMenor.CasillaActual.IndexLocal
			&& CaminoPosible.CasillaActual.HIDuenyo == STConFMenor.CasillaActual.HIDuenyo
			){
				CaminosPosibles.Remove(CaminoPosible);
				break;
			}
		}*/

		STConFMenor.CosteMovimiento = TNumericLimits<int>::Max();

		TArray<FDatosCasillas> Casillas;

		TMap <FDatosCasillas, AZona*> CasillasConZonas = ComprobarCaminosAdyacentes(STConFMenor.ZonaPerteneciente, STConFMenor.CasillaActual.GridPosition, CaminoFin);
		CasillasConZonas.GetKeys(Casillas);

		for(const FDatosCasillas& CasillaActual : Casillas){
			CaminosPosibles.Add(FMovimientoEnemigo(STConFMenor.CantidadRecorrida, 0, 0, CasillaActual, STConFMenor.CasillaActual, *CasillasConZonas.Find(CasillaActual)));
			//Actually
		}
		
	}

	bool Fin = true;
	TMap<FDatosCasillas, FDatosCasillas> DatosCasillaCamino;
	TArray<FDatosCasillas> LlavesCaminoFin;
	TArray<FDatosCasillas> RutaARellenar;

	CaminoFin.GenerateKeyArray(LlavesCaminoFin);
	DatosCasillaCamino.Add(LlavesCaminoFin.Last(), *CaminoFin.Find(LlavesCaminoFin.Last()));

	while(Fin){
		TArray<FDatosCasillas> LLavesDatosCasillaCamino;
		DatosCasillaCamino.GenerateKeyArray(LLavesDatosCasillaCamino);
		RutaARellenar.Add(LLavesDatosCasillaCamino[0]);

		TArray<FDatosCasillas> ValoresDatosCasillas;
		DatosCasillaCamino.GenerateValueArray(ValoresDatosCasillas);

		if(CaminoFin.Find(ValoresDatosCasillas[0])) {
			DatosCasillaCamino.Add(ValoresDatosCasillas[0], *CaminoFin.Find(ValoresDatosCasillas[0]));
			DatosCasillaCamino.Remove(LLavesDatosCasillaCamino[0]);

			DatosCasillaCamino.GenerateValueArray(ValoresDatosCasillas);
			if(DatosCasillaCamino.Find(ValoresDatosCasillas[0])) {
				Fin = false;
				//Actually
			}
		}
	}
	
	return RutaARellenar;
}

TMap<FDatosCasillas, AZona*> UEnemigoManager::ComprobarCaminosAdyacentes(AZona* Zona, FVector2D Posicion, TMap<FDatosCasillas, FDatosCasillas> CaminoFinal)
{
	TMap<FVector2D, AZona*> IndexPosibles;
	bool Agregar;
	FVector2D PosicionesPosibles;
	AZona* ZonaAAgregar;
	for(int Index = 0 ; Index < 4 ; Index++){
		ComprobarAdyacentesYX(
			Posicion
			, (Index % 2 == 0 ? 1 : -1)
			, (Index % 2 == 0 ? 0 : MundoManager->GetTamanyoLadoZona() - 1)
			, Zona, (Index <= 1 ? false : true)
			, Agregar
			, ZonaAAgregar
			, PosicionesPosibles
		);
		if(Agregar){
			IndexPosibles.Add(PosicionesPosibles, ZonaAAgregar);
		}
	}

	TMap<FDatosCasillas, AZona*> CaminoDeCasillas;
	TArray<FVector2D> Indexes;
	IndexPosibles.GetKeys(Indexes);

	for( FVector2D PosicionPosible : Indexes){
		TArray<FDatosCasillas> Datos;
		CaminoFinal.GetKeys(Datos);
		if (
			!(Datos.Contains((*IndexPosibles.Find(PosicionPosible))->GetDatosCasillas()[PosicionPosible.Y * MundoManager->GetTamanyoLadoZona() + PosicionPosible.X]))
			&& (*IndexPosibles.Find(PosicionPosible))->GetDatosCasillas()[PosicionPosible.Y * MundoManager->GetTamanyoLadoZona() + PosicionPosible.X].Tipo == ETipoCasilla::Puente
			) {
			if((*IndexPosibles.Find(PosicionPosible))->GetDatosCasillas()[PosicionPosible.Y * MundoManager->GetTamanyoLadoZona() + PosicionPosible.X].PuenteAsociado->GetBajado()){
				CaminoDeCasillas.Add((*IndexPosibles.Find(PosicionPosible))->GetDatosCasillas()[PosicionPosible.Y * MundoManager->GetTamanyoLadoZona() + PosicionPosible.X], *IndexPosibles.Find(PosicionPosible));
			}
		}
		else {
			if (
				!(Datos.Contains((*IndexPosibles.Find(PosicionPosible))->GetDatosCasillas()[PosicionPosible.Y * MundoManager->GetTamanyoLadoZona() + PosicionPosible.X]))
				&& ((*IndexPosibles.Find(PosicionPosible))->GetDatosCasillas()[PosicionPosible.Y * MundoManager->GetTamanyoLadoZona() + PosicionPosible.X].Tipo == ETipoCasilla::Camino
				|| (*IndexPosibles.Find(PosicionPosible))->GetDatosCasillas()[PosicionPosible.Y * MundoManager->GetTamanyoLadoZona() + PosicionPosible.X].Tipo == ETipoCasilla::Objetivo)
			) {
				CaminoDeCasillas.Add((*IndexPosibles.Find(PosicionPosible))->GetDatosCasillas()[PosicionPosible.Y * MundoManager->GetTamanyoLadoZona() + PosicionPosible.X], *IndexPosibles.Find(PosicionPosible));
			}
		}
	}
	
	return CaminoDeCasillas;
}


void UEnemigoManager::ComprobarAdyacentesYX(FVector2D PosicionCentral, float Valor, float ValorComprobacionContraria, AZona* Zona, bool YX, bool& Agregar, AZona*& Z, FVector2D& PosicionPosible)
{
	auto SetDatosADevolver = [&](AZona* InZona, FVector2D InPosicionPosible, bool InAgregar)
	{
			Z = InZona;
			PosicionPosible = InPosicionPosible;
			Agregar = InAgregar;
	};
	
	FVector2D VectorYX1 = YX ? FVector2D(PosicionCentral.X, PosicionCentral.Y + Valor) : FVector2D(PosicionCentral.X + Valor, PosicionCentral.Y);
	
	if(!MundoManager->ComprobarLimitesDeMatriz(VectorYX1, MundoManager->GetTamanyoLadoZona())){
		if(Zona->GetDatosCasillas()[MundoManager->GetZonaManager()->ObtenerIndexConPosicionCasillasOZonas(PosicionCentral, MundoManager->GetTamanyoLadoZona())].Tipo == ETipoCasilla::Puente){
			
		FVector2D VectorYX2 = MundoManager->GetZonaManager()->ObtenerPosicionConIndexCasillasOZonas(MundoManager->GetMapaZonas().Find(Zona), MundoManager->GetTamanyoLadoMundo());
			VectorYX2 = YX ? FVector2D(VectorYX2.X, VectorYX2.Y + Valor) : FVector2D(VectorYX2.X + Valor, VectorYX2.Y);
			
			if(MundoManager->ComprobarLimitesDeMatriz(VectorYX2, MundoManager->GetTamanyoLadoMundo())){
				
				AZona* ZonaAPasar = MundoManager->GetMapaZonas()[MundoManager->GetZonaManager()->ObtenerIndexConPosicionCasillasOZonas(VectorYX2, MundoManager->GetTamanyoLadoMundo())];
					
				for (const FDatosCasillas& item : ZonaAPasar->GetDatosCasillasPuentes()) {
							
					if (YX) {
						if(item.GridPosition == FVector2D(VectorYX1.X, ValorComprobacionContraria)){
							SetDatosADevolver(ZonaAPasar, item.GridPosition, true);
							return;
						}
					}
					else {
						if (item.GridPosition == FVector2D(ValorComprobacionContraria,VectorYX1.Y)) {
							SetDatosADevolver(ZonaAPasar, item.GridPosition, true);
							return;
						}
					}	
				}
			}else{
				SetDatosADevolver(nullptr, FVector2D(0.f, 0.f), false);
				return;
			}
		}else{
			SetDatosADevolver(nullptr, FVector2D(0.f, 0.f), false);
			return;
		}
		
	}else{
		SetDatosADevolver(Zona, VectorYX1, true);
		return;
	}
	
}

TArray<AEnemigo*> UEnemigoManager::GenerarEnemigosInicioPartida()
{
	
	TArray<TSubclassOf<AActor>> Clases = UClaseDeUtilidades::ObtenerTodasLasClasesHijas(AEnemigo::StaticClass());

	int Index = 0;
	TArray<AEnemigo*> EnemigosGenerados;
	uint8 MaxEnemigosPorTipo = 100;

	for (TSubclassOf<AActor> item : Clases)
	{
		
		while (EnemigosGenerados.Num() < MaxEnemigosPorTipo * (Index + 1))
		{
			//SPAWN ENEMIGO
			AEnemigo* Enemigo = GetWorld()->SpawnActor<AEnemigo>(

				item,
				FTransform(FRotator::ZeroRotator, FVector(0, 0, 1000), FVector(1, 1, 1))
			);

			//CHAPUCERO??
			AAIEnemigoController* AIEnemigo = Cast<AAIEnemigoController>(Enemigo->GetController());
			AIEnemigo->SetMundoManager(MundoManager);
			EnemigosGenerados.Add(Enemigo);
		
			DesActivarEnemigo(Enemigo,false);

		} 
		
	}
	
	return EnemigosGenerados;

}

void UEnemigoManager::GenerarLootInicioPartida()
{
	//FALTA ,ESTO LO HACE 2 VECES UNA POr MenuInicial y la otra en el mundo habria q cambiarlo
	TArray<TSubclassOf<AActor>> Clases = UClaseDeUtilidades::ObtenerTodasLasClasesHijas(ALoot::StaticClass());
	
	for (int i = 0 ;i < 20;i++) {

	ALoot* NLoot = GetWorld()->SpawnActor<ALoot>(
		Clases[0],
		FVector(0,0,0),
		FRotator::ZeroRotator
	);
	
	LootDisponible.Add(NLoot);
	
	}
}

void UEnemigoManager::DesActivarEnemigo(AEnemigo* Enemigo, bool Activar)
{
	UClaseDeUtilidades::ActivarDesactivarActor(Enemigo, Activar);
	if (Activar) {
		Enemigo->GetMesh()->Activate();
		Enemigo->GetCharacterMovement()->Activate();
		AAIEnemigoController* AI =Cast<AAIEnemigoController>(Enemigo->GetController());
		Enemigo->GetCharacterMovement()->GravityScale = 1.0f;
		AI->Avanzar();
	}
	else {
		Enemigo->GetCharacterMovement()->Deactivate();
		Enemigo->GetMesh()->Deactivate();
		Enemigo->GetCharacterMovement()->GravityScale = 0.0f;
	}
}

void UEnemigoManager::PosicionarEnemigo(TArray<FDatosCasillas> Ruta, FDatosCasillas DatosCasilla, AZona* Zona)
{
	
	//Habria que filtar aqui en caso de tipos de enemigo

	int Index = 0;
	AEnemigo* Enemigo;

	do{
		Enemigo = EnemigosGestionables[Index];
	
		Index++;

	} while (Enemigo->IsHidden() == false);


	FVector2D Posicion = DatosCasilla.GridPosition * MundoManager->GetTamanyoCasilla() + FVector2D(Zona->GetActorLocation().Y, Zona->GetActorLocation().X);

	Enemigo->SetActorLocation(FVector(Posicion.Y,Posicion.X,200));
	Enemigo->SetRuta(Ruta);
	Enemigo->SetLoot({ ETipoDeLoot::Dientes });
	Enemigo->SetVida(Enemigo->GetVidaMax());
	DesActivarEnemigo(Enemigo,true);
}

bool UEnemigoManager::DetectarFinOleada()
{
	//Devuelve false cuando encuentra el primer elemento que no cumple la condición
	return Algo::AllOf(EnemigosGestionables, [](AEnemigo* Enemigo) {
		return !Enemigo->GetMesh()->IsActive();
	});
}
