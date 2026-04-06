#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PrimerParcialGameMode.generated.h"

UCLASS()
class PRIMERPARCIAL_API APrimerParcialGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	APrimerParcialGameMode();

protected:
	virtual void BeginPlay() override;

private:
	// ENCAPSULACIÓN Y CONTENEDOR: Arreglo que almacena TODOS los muros de cualquier tipo
	UPROPERTY()
	TArray<class AMuros*> ContenedorMuros;
	// CONTENEDOR PARA LOS ENEMIGOS/NAVES (Parte I)
	UPROPERTY()
	TArray<class AEnemigo*> ContenedorEnemigos;
};