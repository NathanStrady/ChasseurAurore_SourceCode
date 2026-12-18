#pragma once

#include "CoreMinimal.h"
#include "SpellTypes.generated.h"

UENUM(BlueprintType, Blueprintable, meta = (DisplayName = "Spell Range Pattern"))
enum class ESpellRangeData_Pattern : uint8
{
    None UMETA(DisplayName = "None"),
    Line UMETA(DisplayName = "Line"),
    Ray UMETA(DisplayName = "Ray"),
    Sweep UMETA(DisplayName = "Sweep"),
    Diagonal UMETA(DisplayName = "Diagonal"),
    HalfDiagonal UMETA(DisplayName = "Half Diagonal"),
    Star UMETA(DisplayName = "Star"),
    Diamond UMETA(DisplayName = "Diamond"),
    Square UMETA(DisplayName = "Square")
};

USTRUCT(BlueprintType, DisplayName = "Spell Data Line of Sight")
struct GRIDSYSTEM_API FSpellRangeData_LineOfSight
{
    GENERATED_BODY()

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
    float HeightFromGround = 150.f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
    float OffsetFromCenter = 0.25f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
    bool bDrawDebugLine = false;
};

USTRUCT(BlueprintType, DisplayName = "Spell Range Data Cast")
struct GRIDSYSTEM_API FSpellRangeData_Cast
{
    GENERATED_BODY()

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Range")
    ESpellRangeData_Pattern Pattern = ESpellRangeData_Pattern::None;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Range", meta = (ClampMin = "0"))
    FIntPoint RangeMinMax = FIntPoint::NoneValue;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
    bool bRequireLineOfSight = false;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (EditCondition = "bRequireLineOfSight", EditConditionHides))
    FSpellRangeData_LineOfSight LineOfSight;

    bool IsSet() const
    {
        return Pattern != ESpellRangeData_Pattern::None
            && RangeMinMax != FIntPoint::NoneValue;
    }
};