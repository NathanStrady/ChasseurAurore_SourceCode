#pragma once

#include "CoreMinimal.h"
#include "CommonTextBlock.h"
#include "CommonUserWidget.h"
#include "Components/SpinBox.h"
#include "SpinBox_Base.generated.h"

class USpinBoxBaseStyle;

UCLASS(Abstract)
class GRIDSYSTEM_API USpinBox_Base : public UCommonUserWidget
{
	GENERATED_BODY()

public:
	USpinBox_Base(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	void SetSliderMinMaxSlider(FVector2D NewSlider);

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	void SetSliderMinMaxValue(FVector2D NewValue);

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	void SetSliderMinMaxFractionalDigits(FVector2D NewDigits);

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	void SetAlwaysUsesDeltaSnap(bool bIsDeltaSnap);

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	void SetDeltaSnap(float NewDelta);

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	void SetSpinBoxStyle(const FSpinBoxStyle& NewStyle, bool bRebuildSlate = true);

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	void SetSpinBoxText(FText NewText);

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	void SetSpinBoxTextStyle(TSubclassOf<UCommonTextStyle> NewStyle);
	
	UFUNCTION(BlueprintCallable, Category="SpinBox")
	void SetStyleAsset(TSubclassOf<USpinBoxBaseStyle> NewStyle);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Text", DisplayName="Spin Box Name")
	FText SpinBox_GlobalName;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Style", meta=(DisplayName="Style Asset"))
	TSubclassOf<USpinBoxBaseStyle> SpinBox_StyleAsset;

	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	TObjectPtr<UCommonTextBlock> SpinBox_GlobalName_TextBlock;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Text", DisplayName="Text Style")
	TSubclassOf<UCommonTextStyle> SpinBox_TextStyle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Style", DisplayName="Style")
	FSpinBoxStyle SpinBox_Style;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Values", DisplayName="Min/Max Slider")
	FVector2D SpinBox_MinMaxSlider = FVector2D(0.f, 1.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Values", DisplayName="Min/Max Value")
	FVector2D SpinBox_MinMaxValue = FVector2D(0.f, 1.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Values", DisplayName="Min/Max Fract Digits")
	FVector2D SpinBox_MinMaxFractionalDigits = FVector2D(1.f, 4.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Snap", DisplayName="Always Uses Delta Snap")
	bool bSpinBox_AlwaysUsesDeltaSnap = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Snap", DisplayName="Delta")
	float SpinBox_Delta = 0.f;
	
	mutable bool bIgnoreValueChanged = false;
	

	
	void DispatchValueChanged();
	void DispatchValueCommitted(ETextCommit::Type CommitMethod);
	
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NotifyValueChanged() PURE_VIRTUAL(USpinBox_Base::NotifyValueChanged, );
	virtual void NotifyValueCommitted(ETextCommit::Type CommitMethod) PURE_VIRTUAL(USpinBox_Base::NotifyValueCommitted, );

	// Applies the global name + text style. Derived classes call Super, then configure their spin boxes.
	virtual void ApplyConfig();

	// Applies style / min-max / snap to one spin box. Derived classes call this per spin box.
	void ApplyConfigToSpinBox(USpinBox* SpinBox) const;
	
	void ApplyTextStyleToLabel(UCommonTextBlock* Label) const;
	
	virtual void NativePreConstruct() override;
private:
	const FSpinBoxStyle& ResolveSpinBoxStyle() const;
	TSubclassOf<UCommonTextStyle> ResolveTextStyle() const;

	
	bool bNotificationsOpen = false;
};