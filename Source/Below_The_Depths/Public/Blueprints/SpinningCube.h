#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpinningCube.generated.h"

UCLASS(Blueprintable)
class BELOW_THE_DEPTHS_API ASpinningCube : public AActor
{
	GENERATED_BODY()

public:
	ASpinningCube();

	virtual void Tick(float DeltaTime) override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spinning Cube")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spinning Cube")
	TObjectPtr<UStaticMeshComponent> CubeMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spinning Cube",
		meta = (ClampMin = "0.0"))
	float SpinSpeedDegreesPerSecond = 90.0f;
};
