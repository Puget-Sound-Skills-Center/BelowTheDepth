#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TopDownHealthWidget.generated.h"

class UProgressBar;

UCLASS()
class BELOW_THE_DEPTHS_API UTopDownHealthWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;

	UFUNCTION()
	void SetHealth(float CurrentHealth, float MaxHealth);

private:
	UPROPERTY(Transient)
	TObjectPtr<UProgressBar> HealthBar;
};
