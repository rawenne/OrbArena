#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OrbGameOverWidget.generated.h"

class UTextBlock;
class UButton;

UCLASS()
class ORBARENA_API UOrbGameOverWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category = "UI")
	void SetFinalStats(int32 FinalScore, int32 FinalWave);

protected:
	UPROPERTY()
	UTextBlock* FinalScoreText = nullptr;

	UPROPERTY()
	UTextBlock* FinalWaveText = nullptr;

	UPROPERTY()
	UButton* RestartButton = nullptr;

	UPROPERTY()
	UButton* QuitButton = nullptr;

	UFUNCTION()
	void OnRestartClicked();

	UFUNCTION()
	void OnQuitClicked();
};
