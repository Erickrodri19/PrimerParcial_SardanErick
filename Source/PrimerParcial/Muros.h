#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Muros.generated.h"

UCLASS()
class PRIMERPARCIAL_API AMuros : public AActor
{
	GENERATED_BODY()

public:
	AMuros();

protected:
	virtual void BeginPlay() override;

	// ENCAPSULACIÓN: Estas variables solo son accesibles por la clase padre y sus hijas (protected)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Componentes")
	class UStaticMeshComponent* MallaMuro;

	FVector PosicionInicial;
	float Velocidad;

public:
	virtual void Tick(float DeltaTime) override;

	// POLIMORFISMO: Método virtual que será sobreescrito por las clases hijas
	virtual void Mover(float DeltaTime);
};