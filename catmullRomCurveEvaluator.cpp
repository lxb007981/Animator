#include "catmullRomCurveEvaluator.h"
#include <assert.h>

void CatmullRomCurveEvaluator::evaluateCurve(const std::vector<Point>& ptvCtrlPts,
	std::vector<Point>& ptvEvaluatedCurvePts,
	const float& fAniLength,
	const bool& bWrap) const
{
	Vec4d v1(1, 2, 3, 4);
	Mat4d v2(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
	ptvEvaluatedCurvePts.clear();
	const int numSamplePoints = 50;
	const Mat4d Basis = Mat4d(
		-1, 3, -3, 1,
		2, -5, 4, -1,
		-1, 0, 1, 0,
		0, 2, 0, 0
	) / 2.0;
	std::vector<Point> controlPoints(ptvCtrlPts);
	controlPoints.insert(controlPoints.begin(), controlPoints.front());
	controlPoints.insert(controlPoints.begin(), controlPoints.front());
	controlPoints.push_back(controlPoints.back());
	controlPoints.push_back(controlPoints.back());
	size_t index = 0;
	size_t CtrlSize = controlPoints.size();
	ptvEvaluatedCurvePts.emplace_back(0.0, controlPoints[0].y);
	ptvEvaluatedCurvePts.push_back(controlPoints[0]);
	Vec4d Px, Py;
	Point P1, P2, P3, P4;
	Vec4d T;
	double t;
	for (; index + 3 < CtrlSize; index++)
	{
		P1 = controlPoints[index];
		P2 = controlPoints[index + 1];
		P3 = controlPoints[index + 2];
		P4 = controlPoints[index + 3];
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
			double x = T * Basis * Px;
			double y = T * Basis * Py;
			if (ptvEvaluatedCurvePts.empty() || x > ptvEvaluatedCurvePts.back().x)
			{
				ptvEvaluatedCurvePts.emplace_back(x, y);
			}
		}
	}
	ptvEvaluatedCurvePts.emplace_back(fAniLength, controlPoints[CtrlSize - 1].y);
}
