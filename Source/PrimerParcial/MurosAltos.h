#pragma once

#include "CoreMinimal.h"
#include "Muros.h"
#include "MurosAltos.generated.h"

UCLASS()
class PRIMERPARCIAL_API AMurosAltos : public AMuros
{
	GENERATED_BODY()
public:
	AMurosAltos();
protected:
	virtual void Mover(float DeltaTime) override;
};