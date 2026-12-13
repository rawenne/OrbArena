#include "OrbHUDWidget.h"
#include "OrbGameMode.h"
#include "OrbPlayer.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Kismet/GameplayStatics.h"

void UOrbHUDWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (!WidgetTree || WidgetTree->RootWidget != nullptr)
	{
		return;
	}

	UCanvasPanel* RootCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
	WidgetTree->RootWidget = RootCanvas;

	// Top-Left Panel: Health + Lives
	UBorder* LeftCard = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("LeftCard"));
	LeftCard->SetBrushColor(FLinearColor(0.02f, 0.04f, 0.08f, 0.72f));
	LeftCard->SetPadding(FMargin(16.0f, 12.0f));
	if (UCanvasPanelSlot* CardSlot = RootCanvas->AddChildToCanvas(LeftCard))
	{
		CardSlot->SetAnchors(FAnchors(0.0f, 0.0f, 0.0f, 0.0f));
		CardSlot->SetOffsets(FMargin(28.0f, 24.0f, 340.0f, 110.0f));
	}

	UVerticalBox* LeftVBox = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("LeftVBox"));
	LeftCard->SetContent(LeftVBox);

	UHorizontalBox* HealthHeader = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass(), TEXT("HealthHeader"));
	LeftVBox->AddChildToVerticalBox(HealthHeader);

	UTextBlock* LabelHP = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("LabelHP"));
	LabelHP->SetText(FText::FromString(TEXT("UNIT BLUE // HP")));
	LabelHP->SetColorAndOpacity(FSlateColor(FLinearColor(0.75f, 0.88f, 1.0f, 1.0f)));
	FSlateFontInfo SmallFont = LabelHP->GetFont();
	SmallFont.Size = 14;
	LabelHP->SetFont(SmallFont);
	if (UHorizontalBoxSlot* HSlot = HealthHeader->AddChildToHorizontalBox(LabelHP))
	{
		HSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	}

	HealthText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("HealthText"));
	HealthText->SetText(FText::FromString(TEXT("100 / 100")));
	HealthText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	HealthText->SetFont(SmallFont);
	HealthHeader->AddChildToHorizontalBox(HealthText);

	HealthBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("HealthBar"));
	HealthBar->SetPercent(1.0f);
	HealthBar->SetFillColorAndOpacity(FLinearColor(0.1f, 0.65f, 1.0f, 1.0f));
	if (UVerticalBoxSlot* BarSlot = LeftVBox->AddChildToVerticalBox(HealthBar))
	{
		BarSlot->SetPadding(FMargin(0.0f, 6.0f, 0.0f, 8.0f));
		BarSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	}

	LivesText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("LivesText"));
	LivesText->SetText(FText::FromString(TEXT("CLONES LEFT: 3")));
	LivesText->SetColorAndOpacity(FSlateColor(FLinearColor(0.9f, 0.95f, 1.0f, 1.0f)));
	LivesText->SetFont(SmallFont);
	LeftVBox->AddChildToVerticalBox(LivesText);

	// Top-Right Panel: Wave + Score
	UBorder* RightCard = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("RightCard"));
	RightCard->SetBrushColor(FLinearColor(0.02f, 0.04f, 0.08f, 0.72f));
	RightCard->SetPadding(FMargin(18.0f, 12.0f));
	if (UCanvasPanelSlot* CardSlot = RootCanvas->AddChildToCanvas(RightCard))
	{
		CardSlot->SetAnchors(FAnchors(1.0f, 0.0f, 1.0f, 0.0f));
		CardSlot->SetAlignment(FVector2D(1.0f, 0.0f));
		CardSlot->SetOffsets(FMargin(-28.0f, 24.0f, 240.0f, 92.0f));
	}

	UVerticalBox* RightVBox = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("RightVBox"));
	RightCard->SetContent(RightVBox);

	WaveText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("WaveText"));
	WaveText->SetText(FText::FromString(TEXT("WAVE 1")));
	WaveText->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.78f, 0.25f, 1.0f)));
	FSlateFontInfo BigFont = WaveText->GetFont();
	BigFont.Size = 20;
	WaveText->SetFont(BigFont);
	RightVBox->AddChildToVerticalBox(WaveText);

	ScoreText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ScoreText"));
	ScoreText->SetText(FText::FromString(TEXT("SCORE: 0")));
	ScoreText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	FSlateFontInfo MedFont = ScoreText->GetFont();
	MedFont.Size = 16;
	ScoreText->SetFont(MedFont);
	if (UVerticalBoxSlot* ScoreSlot = RightVBox->AddChildToVerticalBox(ScoreText))
	{
		ScoreSlot->SetPadding(FMargin(0.0f, 4.0f, 0.0f, 0.0f));
	}
}

void UOrbHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (AOrbPlayer* Player = Cast<AOrbPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0)))
	{
		const float Pct = (Player->MaxHealth > 0.0f) ? (Player->HealthPoints / Player->MaxHealth) : 0.0f;
		if (HealthBar)
		{
			HealthBar->SetPercent(FMath::Clamp(Pct, 0.0f, 1.0f));
			const FLinearColor BarColor = (Pct > 0.35f)
				? FLinearColor(0.1f, 0.65f, 1.0f, 1.0f)
				: FLinearColor(1.0f, 0.2f, 0.2f, 1.0f);
			HealthBar->SetFillColorAndOpacity(BarColor);
		}
		if (HealthText)
		{
			HealthText->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), FMath::CeilToInt(Player->HealthPoints), FMath::CeilToInt(Player->MaxHealth))));
		}
	}

	if (AOrbGameMode* GM = Cast<AOrbGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
	{
		if (LivesText)
		{
			LivesText->SetText(FText::FromString(FString::Printf(TEXT("CLONES LEFT: %d"), GM->Lives)));
		}
		if (WaveText)
		{
			WaveText->SetText(FText::FromString(FString::Printf(TEXT("WAVE %d"), GM->CurrentWave)));
		}
		if (ScoreText)
		{
			ScoreText->SetText(FText::FromString(FString::Printf(TEXT("SCORE: %d"), GM->Score)));
		}
	}
}
