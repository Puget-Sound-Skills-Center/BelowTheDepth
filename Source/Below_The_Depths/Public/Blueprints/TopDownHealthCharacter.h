#pragma once

#include "CoreMinimal.h"
#include "Engine/EngineTypes.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"
#include "TopDownHealthCharacter.generated.h"

class UTopDownHealthWidget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
	FOnTopDownHealthChanged,
	float, CurrentHealth,
	float, MaxHealth);

UCLASS(Blueprintable)
class BELOW_THE_DEPTHS_API ATopDownHealthCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void PawnClientRestart() override;
	virtual float TakeDamage(
		float DamageAmount,
		FDamageEvent const& DamageEvent,
		AController* EventInstigator,
		AActor* DamageCauser) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health", meta = (ClampMin = "1.0"))
	float MaxHealth = 100.0f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Health")
	float CurrentHealth = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health", meta = (ClampMin = "0.0"))
	float InvulnerabilityDuration = 2.5f;

	UPROPERTY(BlueprintAssignable, Category = "Health")
	FOnTopDownHealthChanged OnHealthChanged;

private:
	void EnsureHealthWidget();
	void EndInvulnerability();

	UPROPERTY(Transient)
	TObjectPtr<UTopDownHealthWidget> HealthWidget;

	FTimerHandle InvulnerabilityTimerHandle;
	bool bIsInvulnerable = false;
};
