#include "bSplineCurveEvaluator.h"
#include <assert.h>

void BSplineCurveEvaluator::evaluateCurve(const std::vector<Point>& ptvCtrlPts,
	std::vector<Point>& ptvEvaluatedCurvePts,
	const float& fAniLength,
	const bool& bWrap) const
{
	ptvEvaluatedCurvePts.clear();
	ptvEvaluatedCurvePts.emplace_back(0, ptvCtrlPts[0].y);
	std::vector<Point> controlPoints(ptvCtrlPts);
	controlPoints.insert(controlPoints.begin(), controlPoints.front());
	controlPoints.insert(controlPoints.begin(), controlPoints.front());
	controlPoints.push_back(controlPoints.back());
	controlPoints.push_back(controlPoints.back());

	const int numSamplePoints = 50;
	const Mat4d Basis = Mat4d(
		-1, 3, -3, 1,
		3, -6, 3, 0,
		-3, 0, 3, 0,
		1, 4, 1, 0
		) / 6.0;
	int index = 0;
	int CtrlSize = controlPoints.size();
	ptvEvaluatedCurvePts.push_back(controlPoints[0]);
	Vec4d Bx, By;
	Point B0, B1, B2, B3;
	Vec4d T;
	double t;
	for (; index <= CtrlSize - 4; index++)
	{
		B0 = controlPoints[index];
		B1 = controlPoints[index + 1];
		B2 = controlPoints[index + 2];
		B3 = controlPoints[index + 3];
		Bx = Vec4d(
			B0.x,
			B1.x,
			B2.x,
			B3.x
		);
		By = Vec4d(
			B0.y,
			B1.y,
			B2.y,
			B3.y
		);
		for (size_t sampleIndex = 0; sampleIndex < numSamplePoints; sampleIndex++)
		{
			t = sampleIndex / (double)numSamplePoints;
			T = Vec4d(t * t * t, t * t, t, 1);
			double x = T * Basis * Bx;
			double y = T * Basis * By;
			ptvEvaluatedCurvePts.emplace_back(x, y);
		}
	}
	ptvEvaluatedCurvePts.push_back(controlPoints[CtrlSize - 1]);
	ptvEvaluatedCurvePts.emplace_back(fAniLength, controlPoints[CtrlSize - 1].y);
}
