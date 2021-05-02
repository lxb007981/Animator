#include "bezierCurveEvaluator.h"
#include <assert.h>

void BezierCurveEvaluator::evaluateCurve(const std::vector<Point>& ptvCtrlPts,
	std::vector<Point>& ptvEvaluatedCurvePts,
	const float& fAniLength,
	const bool& bWrap,
	const float& tension,
	const int& endDerivative,
	const bool& enableEndDerivative
) const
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
	std::vector<Point>controlPoints(ptvCtrlPts);
	size_t CtrlSize = ptvCtrlPts.size();
	double yStart;
	double x1, x2, y1, y2;
	bool threeKControlPoints = false;
	if (bWrap) {
		x1 = ptvCtrlPts[0].x; y1 = ptvCtrlPts[0].y;
		x2 = ptvCtrlPts[1].x; y2 = ptvCtrlPts[1].y;
		yStart = y2 - (fAniLength - x2) * (y2 - y1) / (fAniLength - x2 + x1);
		if (CtrlSize % 3) {
			// not 3k control points
			ptvEvaluatedCurvePts.emplace_back(0.0, yStart);
		}
		else {
			//3k control points
			controlPoints.emplace_back(fAniLength + x1, y1);
			CtrlSize += 1;
			threeKControlPoints = true;
		}
	}
	else {
		ptvEvaluatedCurvePts.emplace_back(0.0, ptvCtrlPts[0].y);
		ptvEvaluatedCurvePts.push_back(ptvCtrlPts[0]);
	}
	Vec4d Px, Py;
	Point P1, P2, P3, P4;
	Vec4d T;
	double t;
	for (; index + 3 < CtrlSize; index += 3)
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
			double x = T * Mb * Px;
			double y = T * Mb * Py;
			if (bWrap && threeKControlPoints) {
				ptvEvaluatedCurvePts.emplace_back(fmod(x, fAniLength), y);
			}
			else {
				ptvEvaluatedCurvePts.emplace_back(x, y);
			}
		}
		if (P4.x < fAniLength)
		{
			ptvEvaluatedCurvePts.push_back(P4);
		}
	}
	for (; index < CtrlSize; ++index)
	{
		if (controlPoints[index].x < fAniLength)
		{
			ptvEvaluatedCurvePts.push_back(controlPoints[index]);
		}
	}
	if (bWrap) {
		if (!threeKControlPoints) {
			// not 3k control points
			ptvEvaluatedCurvePts.emplace_back(fAniLength, yStart);
		}
		else {

		}
	}
	else {
		ptvEvaluatedCurvePts.emplace_back(fAniLength, ptvCtrlPts[CtrlSize - 1].y);
	}
}
