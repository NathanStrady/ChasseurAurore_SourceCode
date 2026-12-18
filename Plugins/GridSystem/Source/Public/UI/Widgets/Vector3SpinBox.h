#pragma once

#include "CoreMinimal.h"
#include "SpinBox_Base.h"
#include "VectorSpinBox_Base.h"
#include "Vector3SpinBox.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVector3Changed, FVector, NewValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVector3Committed, FVector, NewValue, ETextCommit::Type, CommitMethod);

UCLASS()
class GRIDSYSTEM_API UVector3SpinBox : public UVectorSpinBox_Base
{
	GENERATED_BODY()

public:
	UVector3SpinBox(const FObjectInitializer& ObjectInitializer);

	UPROPERTY(BlueprintAssignable, Category="SpinBox|Events")
	FOnVector3Changed OnValueChanged;

	UPROPERTY(BlueprintAssignable, Category="SpinBox|Events")
	FOnVector3Committed OnValueCommitted;

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	FVector GetValue() const;

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	void SetValue(FVector NewValue);

protected:
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	TObjectPtr<USpinBox> SpinBox_X;

	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	TObjectPtr<USpinBox> SpinBox_Y;

	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	TObjectPtr<USpinBox> SpinBox_Z;

	UPROPERTY(BlueprintReadOnly, meta=(BindWidgetOptional))
	TObjectPtr<UCommonTextBlock> TextBlock_X;

	UPROPERTY(BlueprintReadOnly, meta=(BindWidgetOptional))
	TObjectPtr<UCommonTextBlock> TextBlock_Y;

	UPROPERTY(BlueprintReadOnly, meta=(BindWidgetOptional))
	TObjectPtr<UCommonTextBlock> TextBlock_Z;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Values", DisplayName="Value")
	FVector Value = FVector::ZeroVector;

	virtual void CollectAxes(TArray<FSpinBoxAxis>& OutAxes) const override;
	virtual void NotifyValueChanged() override;
	virtual void NotifyValueCommitted(ETextCommit::Type CommitMethod) override;
	virtual void ApplyConfig() override;
};