#pragma once


#include <vector>


/// Cumulative distribution of the star radii.
///
/// The surface brightness is the sum of an exponential disk (Freeman) and a
/// de Vaucouleurs bulge, the red curve of figure 5.2 in the article
/// "Rendering spiral galaxies" (https://beltoforion.de/en/spiral_galaxy_renderer).
/// With the dimensionless radius x = R / R_D and the central disk brightness
/// I_0 as unit:
///
///     disk  = exp(-x)
///     bulge = 0.5 * exp(-7.669 * ((x / 0.5)^0.25 - 1))
///     I(R)  = disk + bulge
///
/// The bulge has its half-light radius at R_e = 0.5 R_D, where its surface
/// brightness is I_e = 0.5 I_0.
///
/// A star radius is drawn according to the light of the whole ring at that
/// radius. The distribution therefore integrates R * I(R) from the centre and
/// is normalised with the integral up to the outer radius. The constant
/// factor 2 pi cancels.
class CumulativeDistributionFunction final
{
public:
	/// \param diskScaleLength Scale length R_D of the exponential disk.
	/// \param maxRadius       Outer radius of the distribution.
	CumulativeDistributionFunction(double diskScaleLength, double maxRadius);

	/// Fraction of the light within radius r (0 <= r <= maximum radius).
	double ProbFromVal(double r) const;

	/// Radius below which the fraction p of the light is found (0 <= p <= 1).
	double ValFromProb(double p) const;

	/// Surface brightness in units of the central disk brightness at x = R / R_D.
	static double SurfaceBrightness(double x);

private:
	/// Number of integration intervals between the centre and the outer radius
	static constexpr int NumSteps = 1000;

	std::vector<double> _radii;
	std::vector<double> _probabilities;

	/// Linear interpolation in the strictly increasing table "from"
	static double Interpolate(double value, const std::vector<double>& from, const std::vector<double>& to);
};
