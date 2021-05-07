#ifndef INCLUDED_C2_INTERPOLAING_CURVE_EVALUATOR_H
#define INCLUDED_C2_INTERPOLAING_CURVE_EVALUATOR_H

#pragma warning(disable : 4786)  

#include "CurveEvaluator.h"

//using namespace std;

class C2InterpolatingCurveEvaluator : public CurveEvaluator
{
public:
	void evaluateCurve(const std::vector<Point>& ptvCtrlPts,
		std::vector<Point>& ptvEvaluatedCurvePts,
		const float& fAniLength,
		const bool& bWrap, const bool& bAdaptive,
		const float& tension,
		const int& endDerivative,
		const bool& enableEndDerivative
	) const override;
};

#endif