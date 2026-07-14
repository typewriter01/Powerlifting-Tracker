#pragma once

#include "models.hpp"

class WilksCalculator {
public:
  static double coefficient(double bodyweightKg, Sex sex);
  static double score(double bodyweightKg, Sex sex, double totalKg);
};

class DotsCalculator {
public:
  static double coefficient(double bodyweightKg, Sex sex);
  static double score(double bodyweightKg, Sex sex, double totalKg);
};

