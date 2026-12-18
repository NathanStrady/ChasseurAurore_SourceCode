// CA_FloorGeneration.cpp
#include "Tool/CA_FloorGeneration.h"

bool UCA_FloorGeneration::Generate(FFloorLayout& OutFloor)
{
	for (auto& Section : SectionsConfig)
	{
		FSectionLayout& NewFloor = OutFloor.Sections.Emplace_GetRef();
		if (!Section->Generate(NewFloor))
		{
			return false;
		}
	}
	return true;
}
