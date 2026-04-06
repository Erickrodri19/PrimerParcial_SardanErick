#pragma once

#include "CoreMinimal.h"
#include "Muros.h"
#include "MurosMoviles.generated.h"

UCLASS()
class PRIMERPARCIAL_API AMurosMoviles : public AMuros
{
	GENERATED_BODY()
public:
	AMurosMoviles();
protected:
	virtual void Mover(float DeltaTime) override;
};