#include "EnemigoTerrestre.h"
#include "UObject/ConstructorHelpers.h"
#include "Math/UnrealMathUtility.h"

AEnemigoTerrestre::AEnemigoTerrestre()
{
	// Malla de Cono para parecer un tanque/vehículo terrestre
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaCono(TEXT("StaticMesh'/Engine/BasicShapes/Cone.Cone'"));
	if (MallaCono.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(MallaCono.Object);
	}
	SetActorScale3D(FVector(5.0f, 5.0f, 5.0f));
	Velocidad = 2.0f;
}

void AEnemigoTerrestre::Mover(float DeltaTime)
{
	// Movimiento en ZigZag (Cíclico en ambos ejes X e Y)
	float TiempoActual = GetGameTimeSinceCreation();

	FVector NuevaPosicion = PosicionInicial;

	// Avanza y retrocede en X, y oscila lateralmente en Y
	NuevaPosicion.X = PosicionInicial.X + (FMath::Sin(TiempoActual * Velocidad * 0.5f) * 400.0f);
	NuevaPosicion.Y = PosicionInicial.Y + (FMath::Cos(TiempoActual * Velocidad) * 300.0f);

	// Aseguramos que se mantenga en el suelo (Z no cambia de la inicial)
	SetActorLocation(NuevaPosicion);
}