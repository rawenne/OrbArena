#include "OrbGameOverWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

void UOrbGameOverWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (!WidgetTree || WidgetTree->RootWidget != nullptr)
	{
		return;
	}

	UCanvasPanel* RootCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
	WidgetTree->RootWidget = RootCanvas;

	UBorder* DimBg = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("DimBg"));
	DimBg->SetBrushColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.65f));
	if (UCanvasPanelSlot* BgSlot = RootCanvas->AddChildToCanvas(DimBg))
	{
		BgSlot->SetAnchors(FAnchors(0.0f, 0.0f, 1.0f, 1.0f));
		BgSlot->SetOffsets(FMargin(0.0f));
	}

	UBorder* CenterCard = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("CenterCard"));
	CenterCard->SetBrushColor(FLinearColor(0.04f, 0.06f, 0.12f, 0.95f));
	CenterCard->SetPadding(FMargin(40.0f, 32.0f));
	if (UCanvasPanelSlot* CardSlot = RootCanvas->AddChildToCanvas(CenterCard))
	{
		CardSlot->SetAnchors(FAnchors(0.5f, 0.5f, 0.5f, 0.5f));
		CardSlot->SetAlignment(FVector2D(0.5f, 0.5f));
		CardSlot->SetOffsets(FMargin(0.0f, 0.0f, 440.0f, 340.0f));
	}

	UVerticalBox* VBox = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("VBox"));
	CenterCard->SetContent(VBox);

	UTextBlock* Title = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Title"));
	Title->SetText(FText::FromString(TEXT("GAME OVER")));
	Title->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.22f, 0.22f, 1.0f)));
	Title->SetJustification(ETextJustify::Center);
	FSlateFontInfo TitleFont = Title->GetFont();
	TitleFont.Size = 36;
	Title->SetFont(TitleFont);
	VBox->AddChildToVerticalBox(Title);

	FinalScoreText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("FinalScoreText"));
	FinalScoreText->SetText(FText::FromString(TEXT("FINAL SCORE: 0")));
	FinalScoreText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	FinalScoreText->SetJustification(ETextJustify::Center);
	FSlateFontInfo StatFont = FinalScoreText->GetFont();
	StatFont.Size = 20;
	FinalScoreText->SetFont(StatFont);
	if (UVerticalBoxSlot* SSlot = VBox->AddChildToVerticalBox(FinalScoreText))
	{
		SSlot->SetPadding(FMargin(0.0f, 18.0f, 0.0f, 4.0f));
	}

	FinalWaveText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("FinalWaveText"));
	FinalWaveText->SetText(FText::FromString(TEXT("WAVE REACHED: 1")));
	FinalWaveText->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.78f, 0.25f, 1.0f)));
	FinalWaveText->SetJustification(ETextJustify::Center);
	FinalWaveText->SetFont(StatFont);
	if (UVerticalBoxSlot* WSlot = VBox->AddChildToVerticalBox(FinalWaveText))
	{
		WSlot->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 24.0f));
	}

	RestartButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("RestartButton"));
	RestartButton->SetBackgroundColor(FLinearColor(0.1f, 0.55f, 1.0f, 1.0f));
	UTextBlock* RestartLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("RestartLabel"));
	RestartLabel->SetText(FText::FromString(TEXT("RESTART")));
	RestartLabel->SetJustification(ETextJustify::Center);
	RestartLabel->SetFont(StatFont);
	RestartButton->SetContent(RestartLabel);
	RestartButton->OnClicked.AddDynamic(this, &UOrbGameOverWidget::OnRestartClicked);
	if (UVerticalBoxSlot* RSlot = VBox->AddChildToVerticalBox(RestartButton))
	{
		RSlot->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 12.0f));
	}

	QuitButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("QuitButton"));
	QuitButton->SetBackgroundColor(FLinearColor(0.35f, 0.15f, 0.15f, 1.0f));
	UTextBlock* QuitLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("QuitLabel"));
	QuitLabel->SetText(FText::FromString(TEXT("QUIT")));
	QuitLabel->SetJustification(ETextJustify::Center);
	QuitLabel->SetFont(StatFont);
	QuitButton->SetContent(QuitLabel);
	QuitButton->OnClicked.AddDynamic(this, &UOrbGameOverWidget::OnQuitClicked);
	VBox->AddChildToVerticalBox(QuitButton);
}

void UOrbGameOverWidget::SetFinalStats(int32 FinalScore, int32 FinalWave)
{
	if (FinalScoreText)
	{
		FinalScoreText->SetText(FText::FromString(FString::Printf(TEXT("FINAL SCORE: %d"), FinalScore)));
	}
	if (FinalWaveText)
	{
		FinalWaveText->SetText(FText::FromString(FString::Printf(TEXT("WAVE REACHED: %d"), FinalWave)));
	}
}

void UOrbGameOverWidget::OnRestartClicked()
{
	UGameplayStatics::OpenLevel(this, FName(TEXT("MainMap")));
}

void UOrbGameOverWidget::OnQuitClicked()
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	UKismetSystemLibrary::QuitGame(GetWorld(), PC, EQuitPreference::Quit, false);
}
