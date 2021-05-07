#include "C2InterpolatingCurveEvaluator.h"
#include <assert.h>

void C2InterpolatingCurveEvaluator::evaluateCurve(const std::vector<Point>& ptvCtrlPts,
	std::vector<Point>& ptvEvaluatedCurvePts,
	const float& fAniLength,
	const bool& bWrap, const bool& bAdaptive,
	const float& tension,
	const int& endDerivative,
	const bool& enableEndDerivative
) const
{
	const double PI = 3.1415926535897932384626;
	ptvEvaluatedCurvePts.clear();
	std::vector<Point> controlPoints(ptvCtrlPts);
	if (bWrap) {
		controlPoints.insert(controlPoints.begin(), Point((ptvCtrlPts.end() - 1)->x - fAniLength, (ptvCtrlPts.end() - 1)->y));
		controlPoints.emplace_back(ptvCtrlPts.begin()->x + fAniLength, ptvCtrlPts.begin()->y);
	}
	else {
		ptvEvaluatedCurvePts.push_back(Point(0.0, ptvCtrlPts.front().y));
	}
	const int numSamplePoints = 50;
	int m = controlPoints.size() - 1;
	vector<double>gamma(m + 1);
	vector<double>delta(m + 1);
	vector<double>Dy(m + 1);
	vector<double>Dx(m + 1);
	if (enableEndDerivative) {
		Dy[0] = Dy[m] = tan(endDerivative * PI / 180.0);
		gamma[0] = 0.0;
		for (size_t i = 1; i <= m - 1; i++)
		{
			gamma[i] = 1.0 / (4.0 - gamma[i - 1]);
		}
		delta[0] = Dy[0];
		for (size_t i = 1; i <= m - 1; i++)
		{
			delta[i] = (3.0 * (controlPoints[i + 1].y - controlPoints[i - 1].y) - delta[i - 1]) * gamma[i];
		}
		for (int i = m - 1; i > 0; i--)
		{
			Dy[i] = delta[i] - gamma[i] * Dy[i + 1];
		}

		Dx[0] = Dx[m] = tan(endDerivative * PI / 180.0);
		gamma[0] = 0.0;
		for (size_t i = 1; i <= m - 1; i++)
		{
			gamma[i] = 1.0 / (4.0 - gamma[i - 1]);
		}
		delta[0] = Dx[0];
		for (size_t i = 1; i <= m - 1; i++)
		{
			delta[i] = (3.0 * (controlPoints[i + 1].x - controlPoints[i - 1].x) - delta[i - 1]) * gamma[i];
		}
		for (int i = m - 1; i > 0; i--)
		{
			Dx[i] = delta[i] - gamma[i] * Dx[i + 1];
		}
	}
	else {
		gamma[0] = 0.5;
		for (size_t i = 1; i <= m - 1; i++)
		{
			gamma[i] = 1.0 / (4.0 - gamma[i - 1]);
		}
		gamma[m] = 1.0 / (2.0 - gamma[m - 1]);
		delta[0] = 3.0 * (controlPoints[1].y - controlPoints[0].y) * gamma[0];
		for (size_t i = 1; i <= m - 1; i++)
		{
			delta[i] = (3.0 * (controlPoints[i + 1].y - controlPoints[i - 1].y) - delta[i - 1]) * gamma[i];
		}
		delta[m] = (3.0 * (controlPoints[m].y - controlPoints[m - 1].y) - delta[m - 1]) * gamma[m];
		Dy[m] = delta[m];
		for (int i = m - 1; i >= 0; i--)
		{
			Dy[i] = delta[i] - gamma[i] * Dy[i + 1];
		}

		delta[0] = 3.0 * (controlPoints[1].x - controlPoints[0].x) * gamma[0];
		for (size_t i = 1; i <= m - 1; i++)
		{
			delta[i] = (3.0 * (controlPoints[i + 1].x - controlPoints[i - 1].x) - delta[i - 1]) * gamma[i];
		}
		delta[m] = (3.0 * (controlPoints[m].x - controlPoints[m - 1].x) - delta[m - 1]) * gamma[m];
		Dx[m] = delta[m];
		for (int i = m - 1; i >= 0; i--)
		{
			Dx[i] = delta[i] - gamma[i] * Dx[i + 1];
		}
	}

	int CtrlSize = controlPoints.size();
	const Mat4d Basis = Mat4d(
		2, -2, 1, 1,
		-3, 3, -2, -1,
		0, 0, 1, 0,
		1, 0, 0, 0
	);
	Point P0, P1;
	Vec4d Bx, By, T;
	double t;
	for (int index = 0; index <= CtrlSize - 2; index++)
	{
		P0 = controlPoints[index];
		P1 = controlPoints[index + 1];
		Bx = Vec4d(
			P0.x,
			P1.x,
			Dx[index],
			Dx[index + 1]
		);
		By = Vec4d(
			P0.y,
			P1.y,
			Dy[index],
			Dy[index + 1]
		);
		for (size_t sampleIndex = 0; sampleIndex < numSamplePoints; sampleIndex++)
		{
			t = sampleIndex / (double)numSamplePoints;
			T = Vec4d(t * t * t, t * t, t, 1);
			double x = T * Basis * Bx;
			double y = T * Basis * By;
			if (ptvEvaluatedCurvePts.empty() || x > ptvEvaluatedCurvePts.back().x)
			{
				ptvEvaluatedCurvePts.emplace_back(x, y);
			}
		}
	}
	if (bWrap) {

	}
	else {
		ptvEvaluatedCurvePts.push_back(Point(fAniLength, ptvCtrlPts.back().y));
	}
}

