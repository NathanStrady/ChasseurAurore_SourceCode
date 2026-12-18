#include "Tool/CA_RunGeneration.h"

bool UCA_RunGeneration::Generate(FMapLayout& OutMapLayout)
{
    
    for (auto& Floor : FloorsConfig)
    {
        FFloorLayout& NewFloor = OutMapLayout.Floors.Emplace_GetRef();
        if (!Floor->Generate(NewFloor))
        {
            return false;
        }
    }
    
    if (!LinkFloors(OutMapLayout))
    {
        return false;
    }
    
    return true;
}

bool UCA_RunGeneration::LinkFloors(FMapLayout& OutMapLayout)
{
    for (int i = 0; i < OutMapLayout.Floors.Num() - 1; i++)
    {
        if (!LinkTwoFloors(OutMapLayout.Floors[i], OutMapLayout.Floors[i + 1]))
        {
            return false;
        }
    }
    
    return true;
}

bool UCA_RunGeneration::LinkTwoFloors(FFloorLayout& Lower, const FFloorLayout& Upper)
{
    const int32 M = Upper.Sections.Num();
    
    for (FSectionLayout& Section : Lower.Sections)
    {
        Section.NextSections.Reset(M);
        for (int32 j = 0; j < M; ++j)
        {
            Section.NextSections.Add(j);
        }
    }
    
    return true;
}
