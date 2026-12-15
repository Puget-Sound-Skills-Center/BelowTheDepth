#include "Blueprints/TopDownHealthCharacter.h"

#include "Blueprints/TopDownHealthWidget.h"
#include "GameFramework/PlayerController.h"

void ATopDownHealthCharacter::BeginPlay()
{
	Super::BeginPlay();

	MaxHealth = FMath::Max(MaxHealth, 0.0f);
	InvulnerabilityDuration = FMath::Max(InvulnerabilityDuration, 0.0f);
	CurrentHealth = MaxHealth;
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
	OnExperienceChanged.Broadcast(
		CurrentExperience,
		ExperienceToNextLevel,
		CurrentLevel);
	EnsureHealthWidget();
}

void ATopDownHealthCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	EnsureHealthWidget();
}

void ATopDownHealthCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (HealthWidget)
	{
		OnHealthChanged.RemoveDynamic(HealthWidget, &UTopDownHealthWidget::SetHealth);
		HealthWidget->RemoveFromParent();
		HealthWidget = nullptr;
	}

	GetWorldTimerManager().ClearTimer(InvulnerabilityTimerHandle);
	Super::EndPlay(EndPlayReason);
}

void ATopDownHealthCharacter::PawnClientRestart()
{
	Super::PawnClientRestart();
	EnsureHealthWidget();
}

void ATopDownHealthCharacter::GrantExperience(int32 ExperienceAmount)
{
	if (ExperienceAmount <= 0)
	{
		return;
	}

	CurrentExperience += ExperienceAmount;
	while (CurrentExperience >= ExperienceToNextLevel)
	{
		CurrentExperience -= ExperienceToNextLevel;
		++CurrentLevel;
		ExperienceToNextLevel += 50;
	}

	OnExperienceChanged.Broadcast(
		CurrentExperience,
		ExperienceToNextLevel,
		CurrentLevel);
}

float ATopDownHealthCharacter::TakeDamage(
	float DamageAmount,
	FDamageEvent const& DamageEvent,
	AController* EventInstigator,
	AActor* DamageCauser)
{
	if (bIsInvulnerable)
	{
		return 0.0f;
	}

	const float AppliedDamage = Super::TakeDamage(
		DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	if (AppliedDamage <= 0.0f)
	{
		return AppliedDamage;
	}

	const float PreviousHealth = CurrentHealth;
	CurrentHealth = FMath::Clamp(CurrentHealth - AppliedDamage, 0.0f, MaxHealth);
	if (!FMath::IsNearlyEqual(PreviousHealth, CurrentHealth))
	{
		OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);

		if (InvulnerabilityDuration > 0.0f)
		{
			bIsInvulnerable = true;
			GetWorldTimerManager().SetTimer(
				InvulnerabilityTimerHandle,
				this,
				&ATopDownHealthCharacter::EndInvulnerability,
				InvulnerabilityDuration,
				false);
		}
	}

	return AppliedDamage;
}

void ATopDownHealthCharacter::EndInvulnerability()
{
	bIsInvulnerable = false;
}

void ATopDownHealthCharacter::EnsureHealthWidget()
{
	if (HealthWidget || !IsLocallyControlled())
	{
		return;
	}

	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (!PlayerController)
	{
		return;
	}

	HealthWidget = CreateWidget<UTopDownHealthWidget>(
		PlayerController, UTopDownHealthWidget::StaticClass());
	if (!HealthWidget)
	{
		return;
	}

	OnHealthChanged.AddDynamic(HealthWidget, &UTopDownHealthWidget::SetHealth);
	HealthWidget->AddToPlayerScreen();
	HealthWidget->SetHealth(CurrentHealth, MaxHealth);
}
