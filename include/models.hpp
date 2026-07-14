#pragma once

#include <string>

enum class Sex { Male, Female };
enum class LiftType { Squat, Bench, Deadlift };

struct UserProfile {
  double bodyweightKg = 90.0;
  Sex sex = Sex::Male;
  int age = 30;
};

struct MacroLog {
  std::string date;
  int calories = 0;
  double proteinG = 0.0;
  double carbsG = 0.0;
  double fatG = 0.0;
  std::string notes;
};

struct LiftLog {
  std::string date;
  LiftType lift = LiftType::Squat;
  double weightKg = 0.0;
  int reps = 1;
  double rpe = 0.0;
};

std::string toString(Sex sex);
std::string toString(LiftType lift);
Sex sexFromString(const std::string &value);
LiftType liftTypeFromString(const std::string &value);
