#include "calculators.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

namespace {
void expectNear(double actual, double expected, double tolerance) {
  assert(std::fabs(actual - expected) <= tolerance);
}
} // namespace

int main() {
  expectNear(WilksCalculator::coefficient(93.0, Sex::Male), 0.7544096350, 0.000001);
  expectNear(WilksCalculator::score(93.0, Sex::Male, 600.0), 452.6457810, 0.000001);
  expectNear(DotsCalculator::score(74.0, Sex::Male, 100.0), 72.3651953, 0.000001);
  expectNear(DotsCalculator::coefficient(74.0, Sex::Male), 0.7236519530, 0.000001);

  bool threw = false;
  try {
    (void)WilksCalculator::score(0.0, Sex::Male, 600.0);
  } catch (const std::invalid_argument &) {
    threw = true;
  }
  assert(threw);

  std::cout << "Calculator tests passed.\n";
}

