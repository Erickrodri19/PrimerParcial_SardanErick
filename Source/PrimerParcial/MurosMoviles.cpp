#include "MurosMoviles.h"
#include "UObject/ConstructorHelpers.h"
#include "Math/UnrealMathUtility.h"

AMurosMoviles::AMurosMoviles()
{
	// Malla de Cubo
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaCubo(TEXT("StaticMesh'/Engine/BasicShapes/Cube.Cube'"));
	if (MallaCubo.Succeeded())
	{
		MallaMuro->SetStaticMesh(MallaCubo.Object);
	}

	// ESCALA: Lo hacemos un rectángulo muy ancho en Y, y regular en X/Z
	SetActorScale3D(FVector(1.0f, 3.5f, 2.0f));

	// VELOCIDAD: Muy lento para que el laberinto sea transitable
	Velocidad = 0.8f;
}

void AMurosMoviles::Mover(float DeltaTime)
{
	float TiempoActual = GetGameTimeSinceCreation();
	FVector NuevaPosicion = PosicionInicial;

	// Se mueve en el eje Y (Izquierda a Derecha) lentamente
	NuevaPosicion.Y = PosicionInicial.Y + (FMath::Sin(TiempoActual * Velocidad) * 150.0f);

	SetActorLocation(NuevaPosicion);
}