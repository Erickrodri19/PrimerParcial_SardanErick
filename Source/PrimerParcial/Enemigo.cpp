#include "Enemigo.h"
#include "UObject/ConstructorHelpers.h"
#include "Math/UnrealMathUtility.h"

AEnemigo::AEnemigo()
{
	PrimaryActorTick.bCanEverTick = true;

	MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
	RootComponent = MallaEnemigo;

	// Malla de Torus (Dona) para la clase Padre
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaDona(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Torus.Shape_Torus'"));
	if (MallaDona.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(MallaDona.Object);
	}

	
	Velocidad = 2.0f;
}

void AEnemigo::BeginPlay()
{
	Super::BeginPlay();
	PosicionInicial = GetActorLocation();
}

void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	Mover(DeltaTime); // Llamada al método polimórfico
}

void AEnemigo::Mover(float DeltaTime)
{
	// Movimiento Circular para la clase Padre
	float TiempoActual = GetGameTimeSinceCreation();
	float Radio = 300.0f;

	FVector NuevaPosicion = PosicionInicial;
	NuevaPosicion.X = PosicionInicial.X + (FMath::Cos(TiempoActual * Velocidad) * Radio);
	NuevaPosicion.Y = PosicionInicial.Y + (FMath::Sin(TiempoActual * Velocidad) * Radio);

	SetActorLocation(NuevaPosicion);
}