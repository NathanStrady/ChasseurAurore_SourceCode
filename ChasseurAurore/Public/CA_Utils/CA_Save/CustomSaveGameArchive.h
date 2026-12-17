#pragma once

#include "Serialization/ObjectAndNameAsStringProxyArchive.h"

struct FCustomSaveGameArchive : public FObjectAndNameAsStringProxyArchive
{
	FCustomSaveGameArchive(FArchive& InInnerArchive)
		: FObjectAndNameAsStringProxyArchive(InInnerArchive, false)
	{
		ArIsSaveGame = true;
		ArNoDelta = true;
	}
};
