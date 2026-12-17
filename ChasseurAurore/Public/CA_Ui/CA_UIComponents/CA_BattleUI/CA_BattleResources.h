// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_Ui/CA_Foundation/CA_BaseBorderInfo.h"
#include "CA_BattleResources.generated.h"

class UCommonTextBlock;
class ACA_PlayerState;
class UProgressBar;
/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_BattleResources : public UCA_BaseBorderInfo
{
	GENERATED_BODY()

protected:
	
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	FText GetSparkAmountText() const;
	
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	TObjectPtr<UProgressBar> EclatsRemains;
	
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	TObjectPtr<UCommonTextBlock> SparkText;
	
private:
	
	void HandleSparksChanged(int32 Current, int32 Max);

	TWeakObjectPtr<ACA_PlayerState> PlayerState;
	FDelegateHandle SparksChangedHandle;
};
