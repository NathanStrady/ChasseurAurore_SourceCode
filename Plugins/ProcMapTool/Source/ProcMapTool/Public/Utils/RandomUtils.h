// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Algo/MaxElement.h"
#include "RandomUtils.generated.h"

USTRUCT(BlueprintType)
struct FRandomUtils
{
	GENERATED_USTRUCT_BODY();

#pragma region Weights
	/// Normalizes map weights to [0, 1] using min-max normalization, mapping the minimum weight to 0 and the maximum to 1.
	/// Preserves relative spacing between values but does not preserve probability ratios.
	/// @tparam T The type of the keys in the map (e.g. float, int32, FName).
	/// @param InMap The input map where keys are values to select and values are their relative weights.
	/// @param OutMap Pointer to the output map receiving the normalized weights.
	/// @return The result of the normalization.
	template <typename T>
	static FORCEINLINE bool TryMinMaxNormalization(const TMap<T, float>& InMap, TMap<T, float>* OutMap = nullptr)
	{
		if (InMap.IsEmpty())
		{
			UE_LOG(LogTemp, Error, TEXT("[TryNormalizeWeightedMap] : InMap is Empty."));
			return false;
		}
		
		if (OutMap == nullptr)
		{
			UE_LOG(LogTemp, Error, TEXT("[TryNormalizeWeightedMap] : OutMap is NULL."));
			return false;
		}
	
		
		const auto* MinPair = Algo::MinElementBy(InMap, [](const TPair<T, float>& Pair)
		{
			return Pair.Value;
		});

		const auto* MaxPair = Algo::MaxElementBy(InMap, [](const TPair<T, float>& Pair)
		{
			return Pair.Value;
		});

		float Min = MinPair->Value;
		float Max = MaxPair->Value;
		float Range = Max - Min;

		if (FMath::IsNearlyZero(Range))
		{
			UE_LOG(LogTemp, Error, TEXT("[TryNormalizeWeightedMap] : All the weight are equal, can't determine a good range."));
			return false;
		}

		
		float InvRange = 1 / Range;
		OutMap->Empty(InMap.Num());
	
		for (auto& Pair : InMap)
		{
			float Value = (Pair.Value - Min) * InvRange;
			OutMap->Emplace(Pair.Key, Value);
		}
		
		return true; 
	}

	/// Normalizes map weights to [0, 1] by dividing each weight by the total sum, preserving relative probabilities.
	/// All output weights sum to 1, with no entry ever reaching 0 (unless its input weight was 0).
	/// @tparam T The type of the keys in the map (e.g. float, int32, FName).
	/// @param InMap The input map where keys are values to select and values are their relative weights.
	/// @param OutMap Pointer to the output map receiving the normalized weights.
	/// @return True if normalization succeeded, false if InMap is empty, OutMap is null, or total weight is zero.
	template <typename T>
	static FORCEINLINE bool TrySumNormalization(const TMap<T, float>& InMap, TMap<T, float>* OutMap = nullptr)
	{
		if (InMap.IsEmpty())
		{
			UE_LOG(LogTemp, Error, TEXT("[TrySumNormalizationMap] : InMap is Empty."));
			return false;
		}
		
		if (OutMap == nullptr)
		{
			UE_LOG(LogTemp, Error, TEXT("[TrySumNormalizationMap] : OutMap is NULL."));
			return false;
		}

		float TotalWeight = 0; 
		for (auto& Pair : InMap)
			TotalWeight += Pair.Value;

		if (FMath::IsNearlyZero(TotalWeight))
		{
			UE_LOG(LogTemp, Error, TEXT("[TrySumNormalizationMap] : Total weight is zero."));
			return false;
		}
		
		float InvTotal = 1.f / TotalWeight;
		OutMap->Empty(InMap.Num());
	
		for (auto& Pair : InMap)
		{
			float Value = Pair.Value * InvTotal;
			OutMap->Emplace(Pair.Key, Value);
		}
		
		return true; 
	}


	/// Selects a key from a weighted map based on a random value R.
	/// @tparam T The type of the keys in the map (e.g. float, int32, FName).
	/// @param InMap The input map where keys are values to select and values are their relative weights.
	/// @param R A random value between 0 and the total weight of the map
	/// @return The selected key, or 0 if the map is empty
	template <typename T>
	static FORCEINLINE T SelectWeightedValue(const TMap<T, float>& InMap, float R)
	{
		if (InMap.IsEmpty())
			return T{};

		if (InMap.Num() == 1)
			return InMap.begin()->Key;
		
		float Cursor = 0;
		for (auto& Pair : InMap)
		{
			Cursor += Pair.Value;
			if (Cursor >= R)
				return Pair.Key;
		}

		return InMap.begin()->Key;
	}

	template <typename T>
	static FORCEINLINE bool WeightedRandomGeneration(const TMap<T, float>& InMap, T& OutValue)
	{
		TMap<T, float> MapNormalize; 
		if (!TrySumNormalization(InMap, &MapNormalize))
		{
			return false; 
		}

		const float R = FMath::FRand();
		OutValue = SelectWeightedValue(MapNormalize, R);
		return true;
	}

	template <typename T>
	static FORCEINLINE bool WeightedRandomGeneration_Seed(const TMap<T, float>& InMap, int32 Seed, T& OutValue)
	{
		TMap<T, float> MapNormalize; 
		if (!TrySumNormalization(InMap, &MapNormalize))
		{
			return false; 
		}

		const FRandomStream rs(Seed);
		const float R = rs.FRand();
		OutValue = SelectWeightedValue(MapNormalize, R);
		return true;
	}
#pragma endregion
};
