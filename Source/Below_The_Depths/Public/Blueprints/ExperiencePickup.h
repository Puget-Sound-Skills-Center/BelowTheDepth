#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ExperiencePickup.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UPrimitiveComponent;

UCLASS(Blueprintable)
class BELOW_THE_DEPTHS_API AExperiencePickup : public AActor
{
	GENERATED_BODY()

public:
	AExperiencePickup();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Experience", meta = (ClampMin = "1"))
	int32 ExperienceAmount = 25;

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void HandlePickupOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComponent,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	UPROPERTY(VisibleAnywhere, Category = "Pickup")
	TObjectPtr<USphereComponent> PickupTrigger;

	UPROPERTY(VisibleAnywhere, Category = "Pickup")
	TObjectPtr<UStaticMeshComponent> VisualMesh;
};
