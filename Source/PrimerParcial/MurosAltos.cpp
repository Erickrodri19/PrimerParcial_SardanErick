#include "MurosAltos.h"
#include "UObject/ConstructorHelpers.h"
#include "Math/UnrealMathUtility.h"

AMurosAltos::AMurosAltos()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaCubo(TEXT("StaticMesh'/Engine/BasicShapes/Cube.Cube'"));
	if (MallaCubo.Succeeded())
	{
		MallaMuro->SetStaticMesh(MallaCubo.Object);
	}

	// ESCALA: También anchos para formar paredes de laberinto
	SetActorScale3D(FVector(1.2f, 3.0f, 2.5f));
}

void AMurosAltos::Mover(float DeltaTime)
{
	// LÓGICA DE DESAPARECER Y REAPARECER
	// Usamos Fmod para crear un ciclo de 4 segundos. 
	// Si el residuo es mayor a 2, se oculta. Si es menor, se muestra. (2 seg visible, 2 seg invisible)

	float TiempoActual = GetGameTimeSinceCreation();
	bool bDebeEstarOculto = FMath::Fmod(TiempoActual, 4.0f) > 2.0f;

	// Cambiamos la visibilidad
	SetActorHiddenInGame(bDebeEstarOculto);

	// Desactivamos/Activamos la colisión para que el jugador pueda pasar cuando no se ve
	SetActorEnableCollision(!bDebeEstarOculto);
}