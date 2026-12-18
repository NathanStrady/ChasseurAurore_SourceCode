#pragma once

#include "CoreMinimal.h"
#include "Styling/SlateTypes.h"
#include "Fonts/SlateFontInfo.h"
#include "Styling/CoreStyle.h"
#include "EnumComboBoxStyle.generated.h"

class UCommonTextStyle;
class FUMGCoreStyle;
/** Style of a UEnumComboBox. Create a Blueprint child and edit its defaults. */
UCLASS(Abstract, Blueprintable, ClassGroup = "UI", meta = (DisplayName = "Enum ComboBox Style"))
class GRIDSYSTEM_API UEnumComboBoxStyle : public UObject
{
	GENERATED_BODY()

public:
	UEnumComboBoxStyle();
	
	/** Closed combo button (normal / hovered / pressed / disabled, arrow, padding). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combo Button")
	FComboBoxStyle ComboBoxStyle ;

	/** Rows of the dropdown list (normal / hovered / selected, text color). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dropdown")
	FTableRowStyle ItemStyle ;

	/** Font and text color come from this CommonUI text style. Empty = engine default font. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Text")
	TSubclassOf<UCommonTextStyle> TextStyle;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Layout")
	FMargin ContentPadding = FMargin(4.f, 2.f);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Layout", meta = (ClampMin = "0"))
	float MaxListHeight = 450.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Layout")
	bool bHasDownArrow = true;
};