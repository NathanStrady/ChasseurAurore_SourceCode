// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SpinBox_Base.h"
#include "Components/SpinBox.h"
#include "SpinBox_WithName.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSpinBoxValueChanged, float, NewValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSpinBoxValueCommitted, float, NewValue, ETextCommit::Type, CommitMethod);

UCLASS()
class GRIDSYSTEM_API USpinBox_WithName : public USpinBox_Base
{
	GENERATED_BODY()

public:
	USpinBox_WithName(const FObjectInitializer& ObjectInitializer);

	UPROPERTY(BlueprintAssignable, Category="SpinBox|Events")
	FOnSpinBoxValueChanged OnValueChanged;

	UPROPERTY(BlueprintAssignable, Category="SpinBox|Events")
	FOnSpinBoxValueCommitted OnValueCommitted;

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	float GetValue() const;

	UFUNCTION(BlueprintCallable, Category="SpinBox")
	void SetValue(float NewValue);
	
	UFUNCTION(BlueprintCallable, Category="SpinBox")
	void SetValueAndNotify(float NewValue);

protected:
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	TObjectPtr<USpinBox> SpinBox;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Values", DisplayName="Value")
	float SpinBox_Value = 0.f;

	virtual void NotifyValueChanged() override;
	virtual void NotifyValueCommitted(ETextCommit::Type CommitMethod) override;
	virtual void ApplyConfig() override;
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void HandleValueChanged(float NewValue) { DispatchValueChanged(); }

	UFUNCTION()
	void HandleValueCommitted(float NewValue, ETextCommit::Type Method) { DispatchValueCommitted(Method); }
};
