#pragma once
#include "GameplayTagContainer.h"
#include "GameplayTagCounter.generated.h"

enum class ETagCountChange : uint8
{
	None,       // Count changed but the tag stayed present (or stayed absent)
	Appeared,   // 0 -> n
	Removed     // n -> 0
};

USTRUCT(BlueprintType)
struct FGameplayTagCounter
{
	GENERATED_BODY()
	
public:
	void Add(const FGameplayTag& Tag, int32 Delta = 1)
	{
		UpdateTagCount(Tag, FMath::Abs(Delta));
	}

	void Remove(const FGameplayTag& Tag, int32 Delta = 1)
	{
		UpdateTagCount(Tag, -FMath::Abs(Delta));
	}
	
	void AddTags(const FGameplayTagContainer& Tags)
	{
		for (const FGameplayTag& T : Tags)
		{
			Add(T);
		}
	}
	
	void RemoveTags(const FGameplayTagContainer& Tags)
	{
		for (const FGameplayTag& T : Tags)
		{
			Remove(T);
		}
	}
	
	void SetCount(const FGameplayTag& Tag, int32 Count)
	{
		if (Count > 0)
		{
			Counts.Add(Tag, Count);
			CurrentTagContainer.AddTag(Tag);
		}
		else
		{
			Counts.Remove(Tag);
			CurrentTagContainer.RemoveTag(Tag);
		}
	}
	
	int32 GetCount(const FGameplayTag& Tag) const
	{
		const int32* Found = Counts.Find(Tag);
		return Found ? *Found : 0;
	}
	
	void Reset() { 
		Counts.Reset(); 
		CurrentTagContainer.Reset();
	}

	const FGameplayTagContainer& GetTags() const
	{
		return CurrentTagContainer;
	}
	
	bool HasMatchingGameplayTag(const FGameplayTag& TagToCheck) const
	{
		return TagToCheck.IsValid() && CurrentTagContainer.HasTag(TagToCheck);
	}

	
	bool HasAllMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const
	{
		return TagContainer.HasAll(TagContainer);
	}

	
	bool HasAnyMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const
	{
		return TagContainer.HasAny(TagContainer);
	}

	bool HasTagExact(const FGameplayTag& TagToCheck) const
	{
		return TagToCheck.IsValid() && CurrentTagContainer.HasTagExact(TagToCheck);
	}

	bool HasAllExact(const FGameplayTagContainer& TagContainer) const
	{
		return TagContainer.HasAllExact(TagContainer);
	}

	bool HasAnyExact(const FGameplayTagContainer& TagContainer) const
	{
		return TagContainer.HasAnyExact(TagContainer);
	}
	
	ETagCountChange UpdateTagCount(const FGameplayTag& Tag, const int32 Delta, int32* OutNewCount = nullptr)
	{
		if (!Tag.IsValid() || Delta == 0)
		{
			if (OutNewCount)
			{
				*OutNewCount = GetCount(Tag);
			}
		
			return ETagCountChange::None;
		}

		const int32 Old = GetCount(Tag);
		const int32 New = FMath::Max(Old + Delta, 0);
		SetCount(Tag, New);

		if (OutNewCount)
		{
			*OutNewCount = New;
		}
	
		
		if (Old == 0 && New > 0)
		{
			return ETagCountChange::Appeared;
		}
	
		
		if (Old > 0 && New == 0)
		{
			return ETagCountChange::Removed;
		}
			
		return ETagCountChange::None;
	}
	
	void UpdateTagsCount(const FGameplayTagContainer& TagContainer, const int32 Delta, FGameplayTagContainer* OutAppeared = nullptr, FGameplayTagContainer* OutRemoved = nullptr)
	{
		if (OutAppeared)
		{
			OutAppeared->Reset();
		}

		if (OutRemoved)
		{
			OutRemoved->Reset();
		}

		for (const FGameplayTag& Tag : TagContainer)
		{
			switch (UpdateTagCount(Tag, Delta))
			{
			case ETagCountChange::Appeared:
				if (OutAppeared)
				{
					OutAppeared->AddTag(Tag);
				}
				break;

			case ETagCountChange::Removed:
				if (OutRemoved)
				{
					OutRemoved->AddTag(Tag);
				}
				break;

			default:
				break;
			}
		}
	}
	
private:
	TMap<FGameplayTag, int32> Counts;
	FGameplayTagContainer CurrentTagContainer;
};
