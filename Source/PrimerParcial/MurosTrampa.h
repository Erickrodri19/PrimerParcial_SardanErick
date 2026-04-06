#pragma once

#include "CoreMinimal.h"
#include "Muros.h"
#include "MurosTrampa.generated.h"

UCLASS()
class PRIMERPARCIAL_API AMurosTrampa : public AMuros
{
	GENERATED_BODY()
public:
	AMurosTrampa();
protected:
	virtual void Mover(float DeltaTime) override;
};