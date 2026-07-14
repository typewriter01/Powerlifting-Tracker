#pragma once

#include "models.hpp"

#include <filesystem>
#include <vector>

class DataStore {
public:
  explicit DataStore(std::filesystem::path dataDirectory);

  UserProfile getProfile() const;
  void saveProfile(const UserProfile &profile) const;

  std::vector<MacroLog> getMacroLogs() const;
  void addMacroLog(const MacroLog &log) const;

  std::vector<LiftLog> getLiftLogs() const;
  void addLiftLog(const LiftLog &log) const;

private:
  std::filesystem::path dataDirectory_;
  std::filesystem::path profileFile() const;
  std::filesystem::path macrosFile() const;
  std::filesystem::path liftsFile() const;
  void ensureDataFiles() const;
};

