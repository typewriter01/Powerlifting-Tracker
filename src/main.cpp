#include "calculators.hpp"
#include "models_json.hpp"
#include "storage.hpp"

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <map>
#include <numeric>

namespace {
using json = nlohmann::json;

void sendJson(httplib::Response &response, const json &payload, int status = 200) {
  response.status = status;
  response.set_content(payload.dump(), "application/json");
}

json errorPayload(const std::string &message) {
  return json{{"error", message}};
}

double totalFromBestLifts(const std::vector<LiftLog> &logs) {
  std::map<LiftType, double> best{{LiftType::Squat, 0.0},
                                  {LiftType::Bench, 0.0},
                                  {LiftType::Deadlift, 0.0}};
  for (const auto &log : logs) {
    best[log.lift] = std::max(best[log.lift], log.weightKg);
  }
  return best[LiftType::Squat] + best[LiftType::Bench] + best[LiftType::Deadlift];
}

json buildDashboard(const DataStore &store) {
  const auto profile = store.getProfile();
  const auto macros = store.getMacroLogs();
  const auto lifts = store.getLiftLogs();

  json prs = {{"squat", 0.0}, {"bench", 0.0}, {"deadlift", 0.0}};
  for (const auto &log : lifts) {
    const auto liftName = toString(log.lift);
    prs[liftName] = std::max(prs[liftName].get<double>(), log.weightKg);
  }

  const double total = totalFromBestLifts(lifts);
  json weeklyAverage = {{"calories", 0.0}, {"proteinG", 0.0}, {"carbsG", 0.0}, {"fatG", 0.0}};
  const auto count = std::min<std::size_t>(macros.size(), 7);
  if (count > 0) {
    for (auto it = macros.end() - static_cast<std::ptrdiff_t>(count); it != macros.end(); ++it) {
      weeklyAverage["calories"] = weeklyAverage["calories"].get<double>() + it->calories;
      weeklyAverage["proteinG"] = weeklyAverage["proteinG"].get<double>() + it->proteinG;
      weeklyAverage["carbsG"] = weeklyAverage["carbsG"].get<double>() + it->carbsG;
      weeklyAverage["fatG"] = weeklyAverage["fatG"].get<double>() + it->fatG;
    }
    weeklyAverage["calories"] = weeklyAverage["calories"].get<double>() / count;
    weeklyAverage["proteinG"] = weeklyAverage["proteinG"].get<double>() / count;
    weeklyAverage["carbsG"] = weeklyAverage["carbsG"].get<double>() / count;
    weeklyAverage["fatG"] = weeklyAverage["fatG"].get<double>() / count;
  }

  return json{{"profile", profile},
              {"prs", prs},
              {"totalKg", total},
              {"wilks", WilksCalculator::score(profile.bodyweightKg, profile.sex, total)},
              {"dots", DotsCalculator::score(profile.bodyweightKg, profile.sex, total)},
              {"weeklyMacroAverage", weeklyAverage}};
}
} // namespace

int main() {
  DataStore store("data");
  httplib::Server server;

  server.set_mount_point("/", "frontend");

  server.Get("/api/profile", [&](const httplib::Request &, httplib::Response &response) {
    sendJson(response, store.getProfile());
  });

  server.Post("/api/profile", [&](const httplib::Request &request, httplib::Response &response) {
    try {
      const auto profile = json::parse(request.body).get<UserProfile>();
      store.saveProfile(profile);
      sendJson(response, profile);
    } catch (const std::exception &error) {
      sendJson(response, errorPayload(error.what()), 400);
    }
  });

  server.Get("/api/macros", [&](const httplib::Request &, httplib::Response &response) {
    sendJson(response, store.getMacroLogs());
  });

  server.Post("/api/macros", [&](const httplib::Request &request, httplib::Response &response) {
    try {
      const auto log = json::parse(request.body).get<MacroLog>();
      store.addMacroLog(log);
      sendJson(response, log, 201);
    } catch (const std::exception &error) {
      sendJson(response, errorPayload(error.what()), 400);
    }
  });

  server.Get("/api/lifts", [&](const httplib::Request &request, httplib::Response &response) {
    auto logs = store.getLiftLogs();
    if (request.has_param("lift")) {
      const auto lift = liftTypeFromString(request.get_param_value("lift"));
      logs.erase(std::remove_if(logs.begin(), logs.end(),
                                [lift](const LiftLog &log) { return log.lift != lift; }),
                 logs.end());
    }
    sendJson(response, logs);
  });

  server.Post("/api/lifts", [&](const httplib::Request &request, httplib::Response &response) {
    try {
      const auto log = json::parse(request.body).get<LiftLog>();
      store.addLiftLog(log);
      sendJson(response, log, 201);
    } catch (const std::exception &error) {
      sendJson(response, errorPayload(error.what()), 400);
    }
  });

  server.Get("/api/scores", [&](const httplib::Request &request, httplib::Response &response) {
    try {
      const auto bodyweight = std::stod(request.get_param_value("bodyweightKg"));
      const auto total = std::stod(request.get_param_value("totalKg"));
      const auto sex = sexFromString(request.get_param_value("sex"));
      sendJson(response, json{{"wilks", WilksCalculator::score(bodyweight, sex, total)},
                              {"dots", DotsCalculator::score(bodyweight, sex, total)}});
    } catch (const std::exception &error) {
      sendJson(response, errorPayload(error.what()), 400);
    }
  });

  server.Get("/api/dashboard", [&](const httplib::Request &, httplib::Response &response) {
    sendJson(response, buildDashboard(store));
  });

  std::cout << "Powerlifting Tracker running at http://localhost:8080\n";
  server.listen("0.0.0.0", 8080);
}
