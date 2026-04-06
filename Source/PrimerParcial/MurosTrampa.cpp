#include "MurosTrampa.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"

AMurosTrampa::AMurosTrampa()
{
	// Malla de Cilindro
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaCilindro(TEXT("StaticMesh'/Engine/BasicShapes/Cylinder.Cylinder'"));
	if (MallaCilindro.Succeeded())
	{
		MallaMuro->SetStaticMesh(MallaCilindro.Object);
	}

	// --- CAMBIO VISUAL: ACOSTAMOS EL CILINDRO ---
	// Rotamos la malla 90 grados en el eje Y para que quede horizontal (rodante)
	MallaMuro->SetRelativeRotation(FRotator(0.0f, 90.0f, 0.0f));

	// ESCALA: Lo hacemos un poco más largo para que cubra más espacio como rodillo
	SetActorScale3D(FVector(1.0f, 2.50f, 2.50f));
	Velocidad = 250.0f;
}

void AMurosTrampa::Mover(float DeltaTime)
{
	APawn* Jugador = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	if (Jugador)
	{
		float Distancia = FVector::Dist(GetActorLocation(), Jugador->GetActorLocation());
		if (Distancia < 500.0f) // Aumentamos un poco el rango de detección
		{
			FVector DireccionHuida = GetActorLocation() - Jugador->GetActorLocation();
			DireccionHuida.Z = 0;
			DireccionHuida.Normalize();

			FVector NuevaPosicion = GetActorLocation() + (DireccionHuida * Velocidad * DeltaTime);
			SetActorLocation(NuevaPosicion);
		}
	}
}