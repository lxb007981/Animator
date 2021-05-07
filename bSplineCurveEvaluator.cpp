#include "bSplineCurveEvaluator.h"
#include <assert.h>

void BSplineCurveEvaluator::evaluateCurve(const std::vector<Point>& ptvCtrlPts,
	std::vector<Point>& ptvEvaluatedCurvePts,
	const float& fAniLength,
	const bool& bWrap, const bool& bAdaptive,
	const float& tension,
	const int& endDerivative,
	const bool& enableEndDerivative
) const
{
	ptvEvaluatedCurvePts.clear();
	double yStart;
	double x1, x2, y1, y2;
	std::vector<Point> controlPoints(ptvCtrlPts);
	if (bWrap) {
		controlPoints.insert(controlPoints.begin(), Point((ptvCtrlPts.end() - 1)->x - fAniLength, (ptvCtrlPts.end() - 1)->y));
		controlPoints.insert(controlPoints.begin(), Point((ptvCtrlPts.end() - 2)->x - fAniLength, (ptvCtrlPts.end() - 2)->y));
		controlPoints.emplace_back(ptvCtrlPts.begin()->x + fAniLength, ptvCtrlPts.begin()->y);
		controlPoints.emplace_back((ptvCtrlPts.begin() + 1)->x + fAniLength, (ptvCtrlPts.begin() + 1)->y);
	}
	else {
		ptvEvaluatedCurvePts.emplace_back(0, ptvCtrlPts[0].y);
		controlPoints.insert(controlPoints.begin(), controlPoints.front());
		controlPoints.insert(controlPoints.begin(), controlPoints.front());
		controlPoints.push_back(controlPoints.back());
		controlPoints.push_back(controlPoints.back());
	}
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
			if (bWrap) {
				ptvEvaluatedCurvePts.emplace_back(fmod(x, fAniLength), y);
			}
			else {
				ptvEvaluatedCurvePts.emplace_back(x, y);
			}
		}
	}
	if (bWrap) {

	}
	else {
		ptvEvaluatedCurvePts.push_back(ptvCtrlPts.back());
		ptvEvaluatedCurvePts.emplace_back(fAniLength, ptvCtrlPts.back().y);
	}
}
