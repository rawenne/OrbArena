#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "OrbDamageable.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UOrbDamageable : public UInterface
{
	GENERATED_BODY()
};

class ORBARENA_API IOrbDamageable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Damage")
	void AffectHealth(float Delta);
};
