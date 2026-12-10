// Fill out your copyright notice in the Description page of Project Settings.


#include "ObjetosColocables/Torretas/CargadorTorretas.h"
#include "ObjetosColocables/Torretas/Torreta.h"
#include "Enemigo/Enemigo.h"
#include "ObjetosColocables/Torretas/Bala.h"
#include "Municion/CajaMunicion.h"
#include "Personaje/Personaje.h"
#include "ClaseDeUtilidades.h"

#include "Components/SphereComponent.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values for this component's properties
UCargadorTorretas::UCargadorTorretas()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

int UCargadorTorretas::GetCapacidadMax()
{
	return this->CapacidadMax;
}

void UCargadorTorretas::SetCapacidadMax(int InCapacidadMaxima)
{
	this->CapacidadMax = InCapacidadMaxima;
}

int UCargadorTorretas::GetMunicion()
{
	return this->Municion;
}

void UCargadorTorretas::SetMunicion(int InMunicion)
{
	this->Municion = InMunicion;
}

TArray<ABala*> UCargadorTorretas::GetBalas()
{
	return this->Balas;
}

void UCargadorTorretas::SetBalas(TArray<ABala*> InBalas)
{
	this->Balas = InBalas;
}

int UCargadorTorretas::GetIndexBalas()
{
	return this->IndexBalas;
}

void UCargadorTorretas::SetIndexBalas(int InIndexBalas)
{
	this->IndexBalas = InIndexBalas;
}

void UCargadorTorretas::Disparo()
{
	if (Municion > 0) {
		if (DisparoUtil()) {
			DispararBala();
		}
		else {
			ATorreta* Torreta = Cast<ATorreta>(GetOwner());
			Torreta->ObjetivoSaldraDeArea();
		}
	}
	else{
	//Agregar logica si no tiene balas
		UStaticMeshComponent* Mesh = this->GetOwner()->FindComponentByClass<UStaticMeshComponent>();

		if (Mesh)
		{
			Mesh->SetMaterial(0, Cast<ATorreta>(GetOwner())->Materiales[2]);
		}
	}
}

bool UCargadorTorretas::DisparoUtil()
{
	ATorreta* TorretaPerteneciente = Cast<ATorreta>(GetOwner());
	TArray<AActor*> PosiblesTorretasMundo;

	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATorreta::StaticClass(), PosiblesTorretasMundo);

	TArray<ATorreta*> RestoTorretasMundo;

	for (AActor* PosibleTorreta : PosiblesTorretasMundo) {
		if (Cast<ATorreta>(PosibleTorreta) && Cast<ATorreta>(PosibleTorreta) != TorretaPerteneciente) RestoTorretasMundo.Add(Cast<ATorreta>(PosibleTorreta));
	}

	if (RestoTorretasMundo.IsEmpty()) return true;
	
	float VidaEnemigo = TorretaPerteneciente->GetObjetivo()->GetVida();
	for (ATorreta* Torreta : RestoTorretasMundo) {
		if (!Torreta->GetActivada()) continue;
		if (Torreta->GetObjetivo() != TorretaPerteneciente->GetObjetivo()) continue;
		if (!Torreta->GetTiempoProximoDisparo().IsValid()) continue;
		if (!(GetWorld()->GetTimerManager().GetTimerRemaining(Torreta->GetTiempoProximoDisparo()) > GetWorld()->GetTimerManager().GetTimerRemaining(TorretaPerteneciente->GetTiempoProximoDisparo()))) continue;
		if (!(Torreta->GetCargadorTorreta()->GetMunicion() > 0)) continue;
		if (VidaEnemigo <= (Torreta->GetCargadorTorreta()->GetBalas()[Torreta->GetCargadorTorreta()->GetIndexBalas()]->GetDanyo())) {
			return false;
		}
		else {
			VidaEnemigo -= Torreta->GetCargadorTorreta()->GetBalas()[Torreta->GetCargadorTorreta()->GetIndexBalas()]->GetDanyo();
		}
	}

	return true;
}

void UCargadorTorretas::DispararBala()
{
	ATorreta* Torreta = Cast<ATorreta>(GetOwner());
	float VelocidadProyectil = 1000.f;
	float TiempoObjetivo = FVector::Dist(FVector(Torreta->GetActorLocation().X, Torreta->GetActorLocation().Y, Torreta->GetActorLocation().Z + 80.f), Torreta->GetObjetivo()->GetActorLocation()) / VelocidadProyectil;

	const float Tolerancia = 0.05f;
	FVector PosicionFinal;
	float Distancia;
	for (int Index = 0; Index < 20; Index++) {
		PosicionFinal = Torreta->GetObjetivo()->PredecirMovimiento(TiempoObjetivo);
		Distancia = FVector::Dist(FVector(Torreta->GetActorLocation().X, Torreta->GetActorLocation().Y, Torreta->GetActorLocation().Z + 80.f), PosicionFinal);

		if (FMath::Abs(Distancia / VelocidadProyectil - TiempoObjetivo) < Tolerancia) {
			break;
		}
		else {
			TiempoObjetivo = Distancia / VelocidadProyectil;
		}
	}

	if (Torreta->GetAreaRango()->GetScaledSphereRadius() > FVector::Dist(Torreta->GetAreaRango()->GetComponentLocation(), PosicionFinal)) {
		Balas[IndexBalas]->ActivarBala(FVector(Torreta->GetActorLocation().X, Torreta->GetActorLocation().Y, Torreta->GetActorLocation().Z + 80.f), UKismetMathLibrary::FindLookAtRotation(FVector(Torreta->GetActorLocation().X, Torreta->GetActorLocation().Y, Torreta->GetActorLocation().Z + 80.f), PosicionFinal), PosicionFinal);
		Municion--;
		IndexBalas = IndexBalas + 1 >= Balas.Num() ? 0 : IndexBalas + 1;
	}
	else {
		Torreta->ObjetivoSaldraDeArea();
	}
}

void UCargadorTorretas::Recargar(TArray<ACajaMunicion*> CajasMunicion) {
	if (Municion != CapacidadMax) {
		for (ACajaMunicion* CajaMunicion : CajasMunicion) {
			if (!CajaMunicion) continue;
			if (TipoMunicionPermitida != CajaMunicion->GetTipoMunicion()) continue;
			Municion = CapacidadMax;
			IndexBalas = 0;

			APersonaje* Personaje = Cast<APersonaje>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
			Personaje->ConsumirMunicion(CajaMunicion);
			return;
		}
	}
}


// Called when the game starts
void UCargadorTorretas::BeginPlay()
{
	Super::BeginPlay();

	for (int i = 0; i < 100; i++) {
		ABala* Bala = GetWorld()->SpawnActorDeferred<ABala>(
			ClaseBala,
			FTransform(FRotator::ZeroRotator, this->GetOwner()->GetActorLocation()),
			nullptr,
			nullptr,
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn
		);
		if (Bala) {
			UClaseDeUtilidades::ActivarDesactivarActor(Bala, false);
			Bala->SetTorreta(Cast<ATorreta>(this->GetOwner()));
			Balas.Add(Bala);
			Bala->FinishSpawning(FTransform(FRotator::ZeroRotator, this->GetOwner()->GetActorLocation()));
		}
	}
	
}


// Called every frame
void UCargadorTorretas::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

