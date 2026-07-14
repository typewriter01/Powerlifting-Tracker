#pragma once

#include "models.hpp"

#include <nlohmann/json.hpp>

void to_json(nlohmann::json &json, const UserProfile &profile);
void from_json(const nlohmann::json &json, UserProfile &profile);

void to_json(nlohmann::json &json, const MacroLog &log);
void from_json(const nlohmann::json &json, MacroLog &log);

void to_json(nlohmann::json &json, const LiftLog &log);
void from_json(const nlohmann::json &json, LiftLog &log);
