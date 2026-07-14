#include "calculators.hpp"

#include <array>
#include <cmath>
#include <stdexcept>

namespace {
double polynomial5(const std::array<double, 6> &c, double x) {
  return c[0] + c[1] * x + c[2] * std::pow(x, 2) + c[3] * std::pow(x, 3) +
         c[4] * std::pow(x, 4) + c[5] * std::pow(x, 5);
}

void validateInputs(double bodyweightKg, double totalKg = 1.0) {
  if (bodyweightKg <= 0.0) {
    throw std::invalid_argument("Bodyweight must be greater than zero.");
  }
  if (totalKg < 0.0) {
    throw std::invalid_argument("Total must not be negative.");
  }
}
} // namespace

double WilksCalculator::coefficient(double bodyweightKg, Sex sex) {
  validateInputs(bodyweightKg);

  const std::array<double, 6> male = {
      47.46178854, 8.472061379, 0.07369410346, -0.001395833811,
      0.00000707665973070743, -0.0000000120804336482315};
  const std::array<double, 6> female = {
      -125.4255398, 13.71219419, -0.03307250631, -0.001050400051,
      0.00000938773881462799, -0.000000023334613884954};

  const auto &coefficients = sex == Sex::Male ? male : female;
  return 600.0 / polynomial5(coefficients, bodyweightKg);
}

double WilksCalculator::score(double bodyweightKg, Sex sex, double totalKg) {
  validateInputs(bodyweightKg, totalKg);
  return coefficient(bodyweightKg, sex) * totalKg;
}

double DotsCalculator::coefficient(double bodyweightKg, Sex sex) {
  validateInputs(bodyweightKg);

  double denominator = 0.0;
  if (sex == Sex::Male) {
    denominator = -0.0000010930 * std::pow(bodyweightKg, 4) +
                  0.0007391293 * std::pow(bodyweightKg, 3) -
                  0.1918759221 * std::pow(bodyweightKg, 2) +
                  24.0900756 * bodyweightKg - 307.75076;
  } else {
    denominator = -0.0000010706 * std::pow(bodyweightKg, 4) +
                  0.0005158568 * std::pow(bodyweightKg, 3) -
                  0.1126655495 * std::pow(bodyweightKg, 2) +
                  13.6175032 * bodyweightKg - 57.96288;
  }

  return 500.0 / denominator;
}

double DotsCalculator::score(double bodyweightKg, Sex sex, double totalKg) {
  validateInputs(bodyweightKg, totalKg);
  return coefficient(bodyweightKg, sex) * totalKg;
}

