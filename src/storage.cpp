#include "storage.hpp"

#include "models_json.hpp"

#include <fstream>

DataStore::DataStore(std::filesystem::path dataDirectory)
    : dataDirectory_(std::move(dataDirectory)) {
  ensureDataFiles();
}

UserProfile DataStore::getProfile() const {
  std::ifstream stream(profileFile());
  nlohmann::json json;
  stream >> json;
  return json.get<UserProfile>();
}

void DataStore::saveProfile(const UserProfile &profile) const {
  std::ofstream stream(profileFile());
  stream << nlohmann::json(profile).dump(2);
}

std::vector<MacroLog> DataStore::getMacroLogs() const {
  std::ifstream stream(macrosFile());
  nlohmann::json json = nlohmann::json::array();
  stream >> json;
  return json.get<std::vector<MacroLog>>();
}

void DataStore::addMacroLog(const MacroLog &log) const {
  auto logs = getMacroLogs();
  logs.push_back(log);
  std::ofstream stream(macrosFile());
  stream << nlohmann::json(logs).dump(2);
}

std::vector<LiftLog> DataStore::getLiftLogs() const {
  std::ifstream stream(liftsFile());
  nlohmann::json json = nlohmann::json::array();
  stream >> json;
  return json.get<std::vector<LiftLog>>();
}

void DataStore::addLiftLog(const LiftLog &log) const {
  auto logs = getLiftLogs();
  logs.push_back(log);
  std::ofstream stream(liftsFile());
  stream << nlohmann::json(logs).dump(2);
}

std::filesystem::path DataStore::profileFile() const {
  return dataDirectory_ / "profile.json";
}

std::filesystem::path DataStore::macrosFile() const {
  return dataDirectory_ / "macros.json";
}

std::filesystem::path DataStore::liftsFile() const {
  return dataDirectory_ / "lifts.json";
}

void DataStore::ensureDataFiles() const {
  std::filesystem::create_directories(dataDirectory_);
  if (!std::filesystem::exists(profileFile())) {
    saveProfile(UserProfile{});
  }
  if (!std::filesystem::exists(macrosFile())) {
    std::ofstream stream(macrosFile());
    stream << "[]";
  }
  if (!std::filesystem::exists(liftsFile())) {
    std::ofstream stream(liftsFile());
    stream << "[]";
  }
}
