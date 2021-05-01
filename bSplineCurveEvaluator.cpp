#include "bSplineCurveEvaluator.h"
#include <assert.h>
#include "bezierCurveEvaluator.h"


/* // suppose this should also work but it doesn't...
void BSplineCurveEvaluator::evaluateCurve(const std::vector<Point>& ptvCtrlPts,
	std::vector<Point>& ptvEvaluatedCurvePts,
	const float& fAniLength,
	const bool& bWrap) const
{
	ptvEvaluatedCurvePts.clear();
	ptvEvaluatedCurvePts.emplace_back(0, ptvCtrlPts[0].y);
	const int numSamplePoints = 100;
	const Mat4d Basis = Mat4d(
		-1, 3, -3, 1,
		3, -6, 3, 0,
		-3, 0, 3, 0,
		1, 4, 1, 0
		) / 6.0;
	int index = 0;
	int CtrlSize = ptvCtrlPts.size();
	ptvEvaluatedCurvePts.push_back(ptvCtrlPts[0]);
	Vec4d Bx, By;
	Point B0, B1, B2, B3;
	Vec4d T;
	double t;
	for (; index <= CtrlSize - 4; index++)
	{
		B0 = ptvCtrlPts[index];
		B1 = ptvCtrlPts[index + 1];
		B2 = ptvCtrlPts[index + 2];
		B3 = ptvCtrlPts[index + 3];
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
	ptvEvaluatedCurvePts.push_back(ptvCtrlPts[CtrlSize - 1]);
	ptvEvaluatedCurvePts.emplace_back(fAniLength, ptvCtrlPts[CtrlSize - 1].y);
}
*/
std::vector<Point> Vec4dToVecPoint(const Vec4d& Vx, const Vec4d& Vy) {
	Point p1(Vx[0], Vy[0]);
	Point p2(Vx[1], Vy[1]);
	Point p3(Vx[2], Vy[2]);
	Point p4(Vx[3], Vy[3]);
	return std::vector<Point>{p1, p2, p3, p4};
}
void BSplineCurveEvaluator::evaluateCurve(const std::vector<Point>& ptvCtrlPts,
	std::vector<Point>& ptvEvaluatedCurvePts,
	const float& fAniLength,
	const bool& bWrap) const
{
	ptvEvaluatedCurvePts.clear();
	ptvEvaluatedCurvePts.emplace_back(0.0, ptvCtrlPts[0].y);

	const Mat4d Basis = Mat4d(
		1, 4, 1, 0,
		0, 4, 2, 0,
		0, 2, 4, 0,
		0, 1, 4, 1
	) / 6.0;
	std::vector<Point> controlPoints(ptvCtrlPts);
	controlPoints.insert(controlPoints.begin(), controlPoints.front());
	controlPoints.insert(controlPoints.begin(), controlPoints.front());
	controlPoints.push_back(controlPoints.back());
	controlPoints.push_back(controlPoints.back());
	ptvEvaluatedCurvePts.push_back(controlPoints[0]);
	int index = 0;
	int CtrlSize = controlPoints.size();

	Vec4d Bx, By, Vx, Vy;
	Point B0, B1, B2, B3;
	Vec4d T;
	BezierCurveEvaluator bezier;
	std::vector<Point> tmp;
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
		Vx = Basis * Bx;
		Vy = Basis * By;
		bezier.evaluateCurve(Vec4dToVecPoint(Vx, Vy), tmp, fAniLength, false);
		ptvEvaluatedCurvePts.insert(ptvEvaluatedCurvePts.end(), tmp.begin() + 1, tmp.end() - 1); // removing the head and tail point
	}
	ptvEvaluatedCurvePts.push_back(controlPoints[CtrlSize - 1]);
	ptvEvaluatedCurvePts.emplace_back(fAniLength, controlPoints[CtrlSize - 1].y);
}
