#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoAereo.generated.h"

UCLASS()
class PRIMERPARCIAL_API AEnemigoAereo : public AEnemigo
{
	GENERATED_BODY()

public:
	AEnemigoAereo();

protected:
	// SOBRESCRITURA DE MÉTODO (Polimorfismo)
	virtual void Mover(float DeltaTime) override;
};