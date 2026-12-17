// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_AISystem/CA_AIConsideration.h"
#include "Curves/CurveFloat.h"

float UCA_AIConsideration::Evaluate(const FCA_AIContext& Ctx, const FCA_AICandidate& Candidate) const
{
	const float Input = FMath::Clamp(GetInput(Ctx, Candidate), 0.f, 1.f);
	const FRichCurve* Rich = ResponseCurve.GetRichCurveConst();
	const float Out = (Rich && Rich->GetNumKeys() > 0) ? Rich->Eval(Input) : Input; // linear fallback
	return FMath::Clamp(Out, 0.f, 1.f);
}
