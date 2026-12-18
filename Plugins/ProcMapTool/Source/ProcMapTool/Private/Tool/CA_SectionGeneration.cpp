// CA_SectionGeneration.cpp
#include "Tool/CA_SectionGeneration.h"

#include "Tool/Settings/CA_RunGeneratorSettings.h"
#include "Utils/RandomUtils.h"

bool UCA_SectionGeneration::Generate(FSectionLayout& OutSection)
{
	for (int32 i = 0; i < NumWagon; i++)
	{
		EWagonType CurrentType;
		if (!FRandomUtils::WeightedRandomGeneration<EWagonType>(UCA_RunGeneratorSettings::Get().RoomTypeRate, CurrentType))
		{
			return false;
		}
		OutSection.Wagons.Add(FWagonLayout(CurrentType));
	}
	return true;
}