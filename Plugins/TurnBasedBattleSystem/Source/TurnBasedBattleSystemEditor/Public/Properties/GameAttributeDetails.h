#pragma once

#include "IDetailCustomization.h"
#include "UObject/WeakFieldPtr.h"
#include "IPropertyTypeCustomization.h"




class FGameAttributeDetails : public IDetailCustomization
{
public:
	static TSharedRef<IDetailCustomization> MakeInstance();
	
private:
	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override;
	
	TSharedPtr<FString> GetPropertyType() const;
	
	TArray<TSharedPtr<FString>> PropertyOptions;
	TSharedPtr<IPropertyHandle> MyProperty;
	
	void OnChangeProperty(TSharedPtr<FString> ItemSelected, ESelectInfo::Type SelectInfo);
	
};

class FGameAttributePropertyDetails : public IPropertyTypeCustomization
{
public:
	static TSharedRef<IPropertyTypeCustomization> MakeInstance();

	virtual void CustomizeHeader(TSharedRef<IPropertyHandle> PropertyHandle, FDetailWidgetRow& HeaderRow,
								 IPropertyTypeCustomizationUtils& Utils) override;

	virtual void CustomizeChildren(TSharedRef<IPropertyHandle> PropertyHandle, IDetailChildrenBuilder& ChildBuilder,
								   IPropertyTypeCustomizationUtils& Utils) override;

private:
	TSharedPtr<IPropertyHandle> MyProperty;
	TSharedPtr<IPropertyHandle> OwnerProperty;
	TSharedPtr<IPropertyHandle> NameProperty;
	
	TArray<TSharedPtr<FString>> PropertyOptions;


	TSharedPtr<FString> CurrentOption;
	
	TSharedPtr<FString>	GetPropertyType() const;

	void OnAttributeChanged(TSharedPtr<FString> NewValue, ESelectInfo::Type SelectInfo);
	void SetAttribute(FProperty* SelectedAttribute) const;
};