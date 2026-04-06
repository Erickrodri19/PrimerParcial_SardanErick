#include "Muros.h"

AMuros::AMuros()
{
	PrimaryActorTick.bCanEverTick = true;

	// Creamos la malla y la establecemos como Root
	MallaMuro = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaMuro"));
	RootComponent = MallaMuro;

	// Cargamos un cubo básico de Unreal por defecto
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Trim.Shape_Trim'"));
	if (MeshAsset.Succeeded())
	{
		MallaMuro->SetStaticMesh(MeshAsset.Object);
	}

	Velocidad = 200.0f; // Velocidad base
}

void AMuros::BeginPlay()
{
	Super::BeginPlay();
	PosicionInicial = GetActorLocation(); // Guardamos la posición donde aparece
}

void AMuros::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Llamamos al método Mover en el Tick. 
	// Gracias al polimorfismo, ejecutará la versión de la clase hija correspondiente.
	Mover(DeltaTime);
}

void AMuros::Mover(float DeltaTime)
{
	// Lógica base vacía. Las clases hijas definirán cómo se mueven.
}