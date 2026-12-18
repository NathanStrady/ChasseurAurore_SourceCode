#pragma once

#include "CoreMinimal.h"
#include "SpinBox_Base.h"
#include "VectorSpinBox_Base.generated.h"

struct FSpinBoxAxis
{
	UCommonTextBlock* Label = nullptr;
	USpinBox* SpinBox = nullptr;
};

UCLASS(Abstract)
class GRIDSYSTEM_API UVectorSpinBox_Base : public USpinBox_Base
{
	GENERATED_BODY()

public:
	UVectorSpinBox_Base(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	float GetAxisValue(int32 AxisIndex) const;

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	void SetAxisValue(int32 AxisIndex, float NewValue);
	
	UFUNCTION(BlueprintCallable, Category="SpinBox")
	void SetAxisValueAndNotify(int32 AxisIndex, float NewValue);

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	void SetAxisName(int32 AxisIndex, FText NewName);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Text", DisplayName="Axis Names")
	TArray<FText> AxisNames;

	virtual void CollectAxes(TArray<FSpinBoxAxis>& OutAxes) const PURE_VIRTUAL(UVectorSpinBox_Base::CollectAxes, );

	virtual void ApplyConfig() override;
	virtual void NativeOnInitialized() override;

private:
	void ForEachAxis(TFunctionRef<void(const FSpinBoxAxis&)> Func) const;

	UFUNCTION()
	void HandleAxis0Changed(float _) { DispatchValueChanged(); }
	UFUNCTION()
	void HandleAxis1Changed(float _) { DispatchValueChanged(); }
	UFUNCTION()
	void HandleAxis2Changed(float _) { DispatchValueChanged(); }

	UFUNCTION()
	void HandleAxis0Committed(float _, ETextCommit::Type Method) { DispatchValueCommitted(Method); }
	UFUNCTION()
	void HandleAxis1Committed(float _, ETextCommit::Type Method) { DispatchValueCommitted(Method); }
	UFUNCTION()
	void HandleAxis2Committed(float _, ETextCommit::Type Method) { DispatchValueCommitted(Method); }
};