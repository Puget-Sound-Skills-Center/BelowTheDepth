#include "Blueprints/TopDownHealthWidget.h"

#include "Components/ProgressBar.h"
#include "Blueprint/WidgetTree.h"

void UTopDownHealthWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (!HealthBar && WidgetTree)
	{
		HealthBar = WidgetTree->ConstructWidget<UProgressBar>(
			UProgressBar::StaticClass(), TEXT("HealthBar"));
		WidgetTree->RootWidget = HealthBar;
	}

	if (HealthBar)
	{
		SetDesiredSizeInViewport(FVector2D(320.0f, 28.0f));
		SetPositionInViewport(FVector2D(32.0f, 32.0f));
	}
}

void UTopDownHealthWidget::NativeDestruct()
{
	HealthBar = nullptr;
	Super::NativeDestruct();
}

void UTopDownHealthWidget::SetHealth(float CurrentHealth, float MaxHealth)
{
	if (!HealthBar)
	{
		return;
	}

	const float Percent = MaxHealth > 0.0f
		? FMath::Clamp(CurrentHealth / MaxHealth, 0.0f, 1.0f)
		: 0.0f;
	HealthBar->SetPercent(Percent);
	HealthBar->SetFillColorAndOpacity(FLinearColor::LerpUsingHSV(
		FLinearColor(0.85f, 0.12f, 0.1f, 1.0f),
		FLinearColor(0.1f, 0.8f, 0.15f, 1.0f),
		Percent));
}
