#include "bezierCurveEvaluator.h"
#include <assert.h>


bool isFlat(const Vec4d& px, const Vec4d& py) {

	Point a[4];
	for (int i = 0; i < 4; i++) {
		a[i] = Point(px[i], py[i]);

	}
	double b = (a[0].distance(a[1]) + a[1].distance(a[2]) + a[2].distance(a[3])) / a[0].distance(a[3]);
	if (b > 1.1)
		return false;
	return true;
}

Point calculate(Point a, Point b) {

	return  Point((a.x + b.x) / 2, (a.y + b.y) / 2);

}
void AdaptiveBezier(std::vector<Point>& ptvEvaluatedCurvePts, const Vec4d& px, const Vec4d& py) {

	Point p1[4];
	for (int i = 0; i < 4; ++i) {
		p1[i] = Point(px[i], py[i]);
	}
	if (isFlat(px, py)) {

		ptvEvaluatedCurvePts.push_back(p1[0]);
		ptvEvaluatedCurvePts.push_back(p1[3]);
		return;
	}
	Point p2[3];
	p2[0] = calculate(p1[0], p1[1]);
	p2[1] = calculate(p1[1], p1[2]);
	p2[2] = calculate(p1[2], p1[3]);

	Point p3[2];
	p3[0] = calculate(p2[0], p2[1]);
	p3[1] = calculate(p2[1], p2[2]);


	Point p = calculate(p3[0], p3[1]);

	AdaptiveBezier(ptvEvaluatedCurvePts, Vec4d(p1[0].x, p2[0].x, p3[0].x, p.x), Vec4d(p1[0].y, p2[0].y, p3[0].y, p.y));
	AdaptiveBezier(ptvEvaluatedCurvePts, Vec4d(p.x, p3[1].x, p2[2].x, p1[3].x), Vec4d(p.y, p3[1].y, p2[2].y, p1[3].y));
}

void BezierCurveEvaluator::evaluateCurve(const std::vector<Point>& ptvCtrlPts,
	std::vector<Point>& ptvEvaluatedCurvePts,
	const float& fAniLength,
	const bool& bWrap, const bool& bAdaptive,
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
		if (bAdaptive)
		{
			AdaptiveBezier(ptvEvaluatedCurvePts, Px, Py);
		}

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

	//printf("EvaluatePts:%d\n", ptvEvaluatedCurvePts.size());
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
