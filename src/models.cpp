#include "models_json.hpp"

#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace {
std::string lower(std::string value) {
  std::transform(value.begin(), value.end(), value.begin(),
                 [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
  return value;
}
} // namespace

std::string toString(Sex sex) {
  return sex == Sex::Male ? "male" : "female";
}

std::string toString(LiftType lift) {
  switch (lift) {
  case LiftType::Squat:
    return "squat";
  case LiftType::Bench:
    return "bench";
  case LiftType::Deadlift:
    return "deadlift";
  }
  return "squat";
}

Sex sexFromString(const std::string &value) {
  const auto normalized = lower(value);
  if (normalized == "male" || normalized == "m") {
    return Sex::Male;
  }
  if (normalized == "female" || normalized == "f") {
    return Sex::Female;
  }
  throw std::invalid_argument("Sex must be male or female.");
}

LiftType liftTypeFromString(const std::string &value) {
  const auto normalized = lower(value);
  if (normalized == "squat") {
    return LiftType::Squat;
  }
  if (normalized == "bench" || normalized == "bench press") {
    return LiftType::Bench;
  }
  if (normalized == "deadlift") {
    return LiftType::Deadlift;
  }
  throw std::invalid_argument("Lift must be squat, bench, or deadlift.");
}

void to_json(nlohmann::json &json, const UserProfile &profile) {
  json = nlohmann::json{{"bodyweightKg", profile.bodyweightKg},
                        {"sex", toString(profile.sex)},
                        {"age", profile.age}};
}

void from_json(const nlohmann::json &json, UserProfile &profile) {
  profile.bodyweightKg = json.value("bodyweightKg", 90.0);
  profile.sex = sexFromString(json.value("sex", "male"));
  profile.age = json.value("age", 30);
}

void to_json(nlohmann::json &json, const MacroLog &log) {
  json = nlohmann::json{{"date", log.date},
                        {"calories", log.calories},
                        {"proteinG", log.proteinG},
                        {"carbsG", log.carbsG},
                        {"fatG", log.fatG},
                        {"notes", log.notes}};
}

void from_json(const nlohmann::json &json, MacroLog &log) {
  log.date = json.value("date", "");
  log.calories = json.value("calories", 0);
  log.proteinG = json.value("proteinG", 0.0);
  log.carbsG = json.value("carbsG", 0.0);
  log.fatG = json.value("fatG", 0.0);
  log.notes = json.value("notes", "");
}

void to_json(nlohmann::json &json, const LiftLog &log) {
  json = nlohmann::json{{"date", log.date},
                        {"lift", toString(log.lift)},
                        {"weightKg", log.weightKg},
                        {"reps", log.reps},
                        {"rpe", log.rpe}};
}

void from_json(const nlohmann::json &json, LiftLog &log) {
  log.date = json.value("date", "");
  log.lift = liftTypeFromString(json.value("lift", "squat"));
  log.weightKg = json.value("weightKg", 0.0);
  log.reps = json.value("reps", 1);
  log.rpe = json.value("rpe", 0.0);
}
