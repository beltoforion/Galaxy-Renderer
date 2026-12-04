#include "CumulativeDistributionFunction.hpp"
#include <cmath>
#include <stdexcept>


CumulativeDistributionFunction::CumulativeDistributionFunction(double diskScaleLength, double maxRadius)
	: _radii{ 0.0 }
	, _probabilities{ 0.0 }
{
	if (!(diskScaleLength > 0) || !(maxRadius > 0))
		throw std::invalid_argument("CumulativeDistributionFunction: scale length and radius must be positive");

	// Light of the ring at radius r, up to the constant factor 2 pi * R_D
	auto ringLight = [diskScaleLength](double r)
	{
		double x = r / diskScaleLength;
		return x * SurfaceBrightness(x);
	};

	_radii.reserve(NumSteps + 1);
	_probabilities.reserve(NumSteps + 1);

	double lightPrev = 0;	// ringLight(0) == 0
	double total = 0;
	for (int i = 1; i <= NumSteps; ++i)
	{
		// Quadratic spacing resolves the steep bulge profile at small radii
		double t = (double)i / NumSteps;
		double r = maxRadius * (t * t);
		double rPrev = _radii.back();
		double light = ringLight(r);

		// Simpson's rule on [rPrev, r]
		total += (r - rPrev) * (lightPrev + 4 * ringLight((rPrev + r) / 2) + light) / 6;
		_radii.push_back(r);
		_probabilities.push_back(total);
		lightPrev = light;
	}

	for (int i = 1; i <= NumSteps; ++i)
		_probabilities[i] /= total;
}


double CumulativeDistributionFunction::SurfaceBrightness(double x)
{
	double disk = std::exp(-x);
	double bulge = 0.5 * std::exp(-7.669 * (std::pow(x / 0.5, 0.25) - 1));
	return disk + bulge;
}


double CumulativeDistributionFunction::ProbFromVal(double r) const
{
	return Interpolate(r, _radii, _probabilities);
}


double CumulativeDistributionFunction::ValFromProb(double p) const
{
	return Interpolate(p, _probabilities, _radii);
}


double CumulativeDistributionFunction::Interpolate(double value, const std::vector<double>& from, const std::vector<double>& to)
{
	std::size_t lo = 0;
	std::size_t hi = from.size() - 1;
	if (!(value >= from[lo] && value <= from[hi]))
		throw std::out_of_range("CumulativeDistributionFunction: value out of range");

	while (hi - lo > 1)
	{
		std::size_t mid = (lo + hi) / 2;
		if (from[mid] <= value)
			lo = mid;
		else
			hi = mid;
	}

	double t = (value - from[lo]) / (from[hi] - from[lo]);
	return to[lo] + t * (to[hi] - to[lo]);
}
