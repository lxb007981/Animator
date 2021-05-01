#include "bezierCurveEvaluator.h"
#include <assert.h>

void BezierCurveEvaluator::evaluateCurve(const std::vector<Point>& ptvCtrlPts,
	std::vector<Point>& ptvEvaluatedCurvePts,
	const float& fAniLength,
	const bool& bWrap) const
{
	Vec4d v1(1, 2, 3, 4);
	Mat4d v2(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
	ptvEvaluatedCurvePts.clear();
	const int numSamplePoints = 50;
	const Mat4d Mb(
		-1, 3, -3, 1,
		3, -6, 3, 0,
		-3, 3, 0, 0,
		1, 0, 0, 0
	);
	size_t index = 0;
	size_t CtrlSize = ptvCtrlPts.size();
	ptvEvaluatedCurvePts.emplace_back(0.0, ptvCtrlPts[0].y);
	ptvEvaluatedCurvePts.push_back(ptvCtrlPts[0]);
	Vec4d Px, Py;
	Point P1, P2, P3, P4;
	Vec4d T;
	double t;
	for (; index + 3 < CtrlSize; index += 3)
	{	
		P1 = ptvCtrlPts[index];
		P2 = ptvCtrlPts[index + 1];
		P3 = ptvCtrlPts[index + 2];
		P4 = ptvCtrlPts[index + 3];
		Px = Vec4d(
			P1.x,
			P2.x,
			P3.x,
			P4.x
			);
		Py = Vec4d(
			P1.y,
			P2.y,
			P3.y,
			P4.y
		);
		for (size_t sampleIndex = 0; sampleIndex < numSamplePoints; sampleIndex++)
		{
			t = sampleIndex / (double)numSamplePoints;
			T = Vec4d(t * t * t, t * t, t, 1);
			double x = T * Mb * Px;
			double y = T * Mb * Py;
			ptvEvaluatedCurvePts.emplace_back(x, y);
		}
		ptvEvaluatedCurvePts.push_back(P4);
	}
	for (; index < CtrlSize; ++index)
	{
		ptvEvaluatedCurvePts.push_back(ptvCtrlPts[index]);
	}
	ptvEvaluatedCurvePts.emplace_back(fAniLength, ptvCtrlPts[CtrlSize - 1].y);
}
