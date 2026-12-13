#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OrbHUDWidget.generated.h"

class UProgressBar;
class UTextBlock;

UCLASS()
class ORBARENA_API UOrbHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

protected:
	UPROPERTY()
	UProgressBar* HealthBar = nullptr;

	UPROPERTY()
	UTextBlock* HealthText = nullptr;

	UPROPERTY()
	UTextBlock* LivesText = nullptr;

	UPROPERTY()
	UTextBlock* WaveText = nullptr;

	UPROPERTY()
	UTextBlock* ScoreText = nullptr;
};
