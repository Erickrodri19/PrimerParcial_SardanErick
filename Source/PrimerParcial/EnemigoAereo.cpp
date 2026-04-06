#include "EnemigoAereo.h"
#include "UObject/ConstructorHelpers.h"
#include "Math/UnrealMathUtility.h"

AEnemigoAereo::AEnemigoAereo()
{
	// Malla de Esfera para simular una nave voladora u OVNI
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaEsfera(TEXT("StaticMesh'/Engine/BasicShapes/Sphere.Sphere'"));
	if (MallaEsfera.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(MallaEsfera.Object);
	}

	// Lo aplanamos un poco para que parezca platillo
	SetActorScale3D(FVector(1.5f, 1.5f, 0.5f));
	Velocidad = 4.0f;
}

void AEnemigoAereo::Mover(float DeltaTime)
{
	// Movimiento Vertical de Arriba hacia Abajo
	float TiempoActual = GetGameTimeSinceCreation();

	FVector NuevaPosicion = PosicionInicial;

	// FMath::Sin + 1.0f asegura que siempre sea positivo (de 0 a 2)
	// Así nunca atraviesa el suelo (Z nunca es menor a PosicionInicial.Z)
	float AlturaExtra = (FMath::Sin(TiempoActual * Velocidad) + 1.0f) * 300.0f;

	NuevaPosicion.Z = PosicionInicial.Z + AlturaExtra;

	SetActorLocation(NuevaPosicion);
}