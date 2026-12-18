#pragma once

#include "CoreMinimal.h"
#include "SpinBox_Base.h"
#include "VectorSpinBox_Base.h"
#include "Vector2SpinBox.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVector2Changed, FVector2D, NewValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVector2Committed, FVector2D, NewValue, ETextCommit::Type, CommitMethod);

UCLASS()
class GRIDSYSTEM_API UVector2SpinBox : public UVectorSpinBox_Base
{
	GENERATED_BODY()

public:
	UVector2SpinBox(const FObjectInitializer& ObjectInitializer);

	UPROPERTY(BlueprintAssignable, Category="SpinBox|Events")
	FOnVector2Changed OnValueChanged;

	UPROPERTY(BlueprintAssignable, Category="SpinBox|Events")
	FOnVector2Committed OnValueCommitted;

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	FVector2D GetValue() const;

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	void SetValue(FVector2D NewValue);

protected:
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	TObjectPtr<USpinBox> SpinBox_X;

	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	TObjectPtr<USpinBox> SpinBox_Y;

	UPROPERTY(BlueprintReadOnly, meta=(BindWidgetOptional))
	TObjectPtr<UCommonTextBlock> TextBlock_X;

	UPROPERTY(BlueprintReadOnly, meta=(BindWidgetOptional))
	TObjectPtr<UCommonTextBlock> TextBlock_Y;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Values", DisplayName="Value")
	FVector2D Value = FVector2D::ZeroVector;

	virtual void CollectAxes(TArray<FSpinBoxAxis>& OutAxes) const override;
	virtual void NotifyValueChanged() override;
	virtual void NotifyValueCommitted(ETextCommit::Type CommitMethod) override;
	virtual void ApplyConfig() override;
};