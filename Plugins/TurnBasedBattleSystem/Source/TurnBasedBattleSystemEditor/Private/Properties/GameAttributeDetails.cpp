#include "TurnBasedBattleSystemEditor/Public/Properties/GameAttributeDetails.h"

#include "DetailWidgetRow.h"
#include "ScopedTransaction.h"
#include "UObject/UObjectIterator.h"
#include "Widgets/Input/SComboBox.h"
#include "Widgets/Text/STextBlock.h"
#include "Attributes/GameAttribute.h"


void FGameAttributeDetails::CustomizeDetails(IDetailLayoutBuilder& DetailBuilder)
{
}

TSharedRef<IPropertyTypeCustomization> FGameAttributePropertyDetails::MakeInstance()
{
	return MakeShareable(new FGameAttributePropertyDetails());
}

void FGameAttributePropertyDetails::CustomizeHeader(TSharedRef<IPropertyHandle> PropertyHandle,
                                                    FDetailWidgetRow& HeaderRow, IPropertyTypeCustomizationUtils& Utils)
{
	MyProperty = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FGameAttribute, Attribute));
	OwnerProperty = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FGameAttribute, AttributeOwner));
	NameProperty = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FGameAttribute, AttributeName));

	PropertyOptions.Empty();
	PropertyOptions.Add(MakeShareable(new FString("None")));
	
	TArray<FProperty*> PropertiesToAdd;
	FGameAttribute::GetAllAttributeProperties(PropertiesToAdd, PropertyHandle->GetProperty()->GetMetaData(TEXT("FilterMetaTag")));

	for (FProperty* Property : PropertiesToAdd)
	{
		PropertyOptions.Add(MakeShareable(new FString(FString::Printf(TEXT("%s.%s"), *Property->GetOwnerVariant().GetName(), *Property->GetName()))));
	}
	
	FString CurrentName;
	if (NameProperty->GetValue(CurrentName) == FPropertyAccess::Success && !CurrentName.IsEmpty())
	{
		UObject* OwnerObj = nullptr;
		OwnerProperty->GetValue(OwnerObj);

		FString OwnerName = OwnerObj ? OwnerObj->GetName() : FString();
		OwnerName.RemoveFromStart(TEXT("REINST_"));
		OwnerName.RemoveFromStart(TEXT("HOTRELOADED_"));

		for (int32 i = 1; i < PropertyOptions.Num(); i++)
		{
			FProperty* Prop = PropertiesToAdd[i - 1];
			if (Prop->GetName() != CurrentName)
			{
				continue;
			}
			
			if (OwnerName.IsEmpty() || Prop->GetOwnerVariant().GetName() == OwnerName)
			{
				CurrentOption = PropertyOptions[i];
				break;
			}
		}
	} else
	{
		CurrentOption = PropertyOptions[0];
	}

	HeaderRow.
		NameContent()
		[
			PropertyHandle->CreatePropertyNameWidget()
		]
	.ValueContent()
		.MinDesiredWidth(500)
		.MaxDesiredWidth(4096)
		[
			SNew(SComboBox<TSharedPtr<FString>>)
			.OptionsSource(&PropertyOptions)
			.InitiallySelectedItem(CurrentOption)
			.OnGenerateWidget_Lambda([](TSharedPtr<FString> Item)
			{
				return SNew(STextBlock).Text(FText::FromString(*Item));
			})
			.OnSelectionChanged(this, &FGameAttributePropertyDetails::OnAttributeChanged)
			[
				SNew(STextBlock)
				.Text_Lambda([this]() { return FText::FromString(*CurrentOption); })
			]
		];
}

void FGameAttributePropertyDetails::CustomizeChildren(TSharedRef<IPropertyHandle> PropertyHandle,
	IDetailChildrenBuilder& ChildBuilder, IPropertyTypeCustomizationUtils& Utils)
{
}

TSharedPtr<FString> FGameAttributePropertyDetails::GetPropertyType() const
{
	if (MyProperty.IsValid())
	{
		FProperty *PropertyValue = nullptr;
		MyProperty->GetValue(PropertyValue);
		if (PropertyValue)
		{
			const FString FullString = PropertyValue->GetOwnerVariant().GetName() + TEXT(".") + PropertyValue->GetName();
			for (int32 i =0; i < PropertyOptions.Num(); i++)
			{
				if (PropertyOptions[i].IsValid() && PropertyOptions[i].Get()->Equals(FullString))
				{
					return PropertyOptions[i];
				}
			}
		}
	}
	return PropertyOptions[0];
}

void FGameAttributePropertyDetails::OnAttributeChanged(TSharedPtr<FString> NewValue, ESelectInfo::Type SelectInfo)
{
	if (!NewValue.IsValid() || SelectInfo == ESelectInfo::Direct)
	{
		return;
	}

	CurrentOption = NewValue;

	FProperty* Property = nullptr;
	FString ClassName, PropertyName;
	if (NewValue->Split(TEXT("."), &ClassName, &PropertyName))
	{
		if (UClass* FoundClass = UClass::TryFindTypeSlow<UClass>(ClassName))
		{
			Property = FindFProperty<FProperty>(FoundClass, *PropertyName);
		}
	}

	SetAttribute(Property);
}

void FGameAttributePropertyDetails::SetAttribute(FProperty* SelectedAttribute) const
{
	if (!MyProperty.IsValid())
	{
		return;
	}

	const FScopedTransaction Transaction(NSLOCTEXT("GameAttribute", "ChangeAttribute", "Change Attribute"));

	MyProperty->SetValue(SelectedAttribute);

	if (OwnerProperty.IsValid())
	{
		OwnerProperty->SetValue(SelectedAttribute ? SelectedAttribute->GetOwnerStruct() : nullptr);
	}

	if (NameProperty.IsValid())
	{
		NameProperty->SetValue(SelectedAttribute ? SelectedAttribute->GetName() : FString());
	}
}


