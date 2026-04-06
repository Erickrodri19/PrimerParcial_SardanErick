#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoTerrestre.generated.h"

UCLASS()
class PRIMERPARCIAL_API AEnemigoTerrestre : public AEnemigo
{
	GENERATED_BODY()

public:
	AEnemigoTerrestre();

protected:
	// SOBRESCRITURA DE MÉTODO (Polimorfismo)
	virtual void Mover(float DeltaTime) override;
};