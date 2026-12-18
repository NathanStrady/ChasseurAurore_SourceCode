#pragma once

#include "CoreMinimal.h"
#include "ProcRunTreeTypes.generated.h"

UENUM(BlueprintType)
enum class EProcRunTreeOrientation : uint8
{
	LeftToRight UMETA(DisplayName = "Left To Right"),
	TopToBottom UMETA(DisplayName = "Top To Bottom"),
};