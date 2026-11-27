#include "RaioForgeSubsystem.h"

extern "C"
{
    struct FRustWallTakeoff
    {
        uint32 StudCount;
        float TrackLinearFeet;
        uint32 Sheets4x12;
        float JointCompoundGallons;
        uint32 ScrewCount;
    };

    FRustWallTakeoff rf_compute_wall_takeoff(float LengthFt, float HeightFt, uint32 OcInches, bool bDoubleSided);
}

FRaioWallEstimate URaioForgeSubsystem::EvaluateWallRun(float LengthFeet, float HeightFeet, int32 OnCenterInches, bool bDoubleSided) const
{
    const FRustWallTakeoff Raw = rf_compute_wall_takeoff(LengthFeet, HeightFeet, static_cast<uint32>(FMath::Max(12, OnCenterInches)), bDoubleSided);
    FRaioWallEstimate Out;
    Out.StudCount = static_cast<int32>(Raw.StudCount);
    Out.Sheets4x12 = static_cast<int32>(Raw.Sheets4x12);
    Out.JointCompoundGallons = Raw.JointCompoundGallons;
    Out.ScrewCount = static_cast<int32>(Raw.ScrewCount);
    return Out;
}
