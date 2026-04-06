#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemigo.generated.h"

UCLASS()
class PRIMERPARCIAL_API AEnemigo : public AActor
{
	GENERATED_BODY()

public:
	AEnemigo();

protected:
	virtual void BeginPlay() override;

	// ENCAPSULAMIENTO: Componente visual protegido
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Componentes")
	class UStaticMeshComponent* MallaEnemigo;

	// ENCAPSULAMIENTO: Atributos protegidos
	float Salud;
	float Velocidad;
	FVector PosicionInicial;

public:
	virtual void Tick(float DeltaTime) override;

	// POLIMORFISMO: Método virtual puro que las hijas van a sobrescribir
	virtual void Mover(float DeltaTime);
};