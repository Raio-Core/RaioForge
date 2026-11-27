#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "RaioForgeSubsystem.generated.h"

USTRUCT(BlueprintType)
struct FRaioWallEstimate
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "RaioForge")
    int32 StudCount = 0;

    UPROPERTY(BlueprintReadOnly, Category = "RaioForge")
    int32 Sheets4x12 = 0;

    UPROPERTY(BlueprintReadOnly, Category = "RaioForge")
    float JointCompoundGallons = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "RaioForge")
    int32 ScrewCount = 0;
};

UCLASS()
class RAIOFORGE_API URaioForgeSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "RaioForge|Takeoff")
    FRaioWallEstimate EvaluateWallRun(float LengthFeet, float HeightFeet, int32 OnCenterInches = 16, bool bDoubleSided = true) const;
};
