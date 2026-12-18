// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "EnumComboBox.generated.h"


class UEnumComboBoxStyle;
class UComboBoxString;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEnumComboBoxValueChangedSignature, int64, NewValue, const FText&,
                                             DisplayName);

UCLASS()
class GRIDSYSTEM_API UEnumComboBox : public UCommonUserWidget
{
	GENERATED_BODY()
	
public:
	/**
	 * Fills the combo box with the entries of the given enum.
	 * Hidden entries and the auto-generated _MAX entry are skipped. The first entry becomes selected.
	 *
	 * @param InEnum Enum to display. Pass nullptr to clear the combo box.
	 */
	UFUNCTION(BlueprintCallable, Category="Enum ComboBox")
	void SetEnum(UEnum* InEnum);

	/** C++ helper: SetEnumType<EMyEnum>(). */
	template <typename TEnum>
	void SetEnumType()
	{
		SetEnum(StaticEnum<TEnum>());
	}
	
	UFUNCTION(BlueprintCallable, Category="Enum ComboBox|Style")
	void SetStyle(TSubclassOf<UEnumComboBoxStyle> InStyle);

	/**
	 * Selects the entry matching the given enum value.
	 *
	 * @param Value Underlying value of the enum entry (static_cast<int64>(MyEnum)).
	 * @param bBroadcast If true, OnValueChanged is broadcast. Default is silent, to avoid feedback loops.
	 * @return True if the value exists in the current enum.
	 */
	UFUNCTION(BlueprintCallable, Category="Enum ComboBox")
	bool SetSelectedValue(int64 Value, bool bBroadcast = false);

	/** Returns the value of the selected entry, or INDEX_NONE if nothing is selected. */
	UFUNCTION(BlueprintPure, Category="Enum ComboBox")
	int64 GetSelectedValue() const;

	/** C++ helper: GetSelectedEnum<EMyEnum>(). Check HasSelection() first. */
	template <typename TEnum>
	TEnum GetSelectedEnum() const
	{
		return static_cast<TEnum>(GetSelectedValue());
	}

	UFUNCTION(BlueprintPure, Category="Enum ComboBox")
	bool HasSelection() const;

	UFUNCTION(BlueprintPure, Category="Enum ComboBox")
	FText GetSelectedDisplayName() const;

	UFUNCTION(BlueprintPure, Category="Enum ComboBox")
	const UEnum* GetEnum() const { return CurrentEnum; }

	virtual void SynchronizeProperties() override;
	
	/** Broadcast when the user picks an entry (not on silent programmatic changes). */
	UPROPERTY(BlueprintAssignable, Category="Enum ComboBox")
	FOnEnumComboBoxValueChangedSignature OnValueChanged;
	
protected:
	virtual void NativeOnInitialized() override;
	virtual void NativePreConstruct() override;


	/** Enum to display, for user defined enum assets. Takes priority over EnumName. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enum ComboBox")
	TSoftObjectPtr<UEnum> EnumAsset;

	/** Enum to display, by name, for C++ enums (e.g. "ECA_BattleResult"). Used when EnumAsset is empty. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enum ComboBox", meta=(GetOptions="GetEnumNameOptions"))
	FString EnumName;

	UPROPERTY(BlueprintReadOnly, Category="Enum ComboBox", meta=(BindWidget))
	TObjectPtr<UComboBoxString> EnumComboBox_ComboBox;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enum ComboBox|Style")
	TSubclassOf<UEnumComboBoxStyle> Style;

private:
	UFUNCTION()
	static TArray<FString> GetEnumNameOptions();
	
	void RefreshSelectedContent();
	
	void ApplyStyle();

	UEnum* ResolveConfiguredEnum() const;
	void Rebuild();

	UFUNCTION()
	void InternalSelectionChanged(FString SelectedItem, ESelectInfo::Type SelectionType);

	UPROPERTY(Transient)
	TObjectPtr<UEnum> CurrentEnum;

	/** Enum values, same order as the options of the combo box. */
	TArray<int64> OptionValues;

	/** True while the combo box is modified from code: prevents broadcasting OnValueChanged. */
	bool bSuppressBroadcast = false;
};
