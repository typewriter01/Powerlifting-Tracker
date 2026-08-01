<<<<<<< HEAD
#STRENGTHUP ----- Powerlifting Tracker

A lightweight C++ web application for powerlifters to track nutrition, log squat/bench/deadlift sessions, calculate relative strength scores, and visualize progress over time.

## Features

- User profile with bodyweight, sex, and age
- Daily macro logging for calories, protein, carbs, fat, and notes
- Lift logging for squat, bench press, and deadlift with weight, reps, and optional RPE
- Wilks 2020 score calculation
- DOTS score calculation
- Dashboard with current PRs, estimated total, Wilks/DOTS scores, and weekly macro averages
- Progression line chart with date filters
- JSON file persistence under `data/`

## Screenshots

Add screenshots here after the app is running.

## Tech Stack

- Backend: C++17 with [cpp-httplib](https://github.com/yhirose/cpp-httplib)
- Data storage: local JSON files with [nlohmann/json](https://github.com/nlohmann/json)
- Frontend: HTML, CSS, and JavaScript served by the C++ backend
- Charts: [Chart.js](https://www.chartjs.org/)
- Build system: CMake

## Project Structure

```text
.
|-- CMakeLists.txt
|-- include/
|   |-- calculators.hpp
|   |-- models.hpp
|   |-- models_json.hpp
|   `-- storage.hpp
|-- src/
|   |-- calculators.cpp
|   |-- main.cpp
|   |-- models.cpp
|   `-- storage.cpp
|-- frontend/
|   |-- app.js
|   |-- index.html
|   `-- styles.css
|-- data/
|   `-- .gitkeep
`-- tests/
    `-- calculator_tests.cpp
```

## Build

Requirements:

- CMake 3.20+
- A C++17 compiler
- Git/network access during the first CMake configure step so CMake can fetch header-only dependencies

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Run

```bash
./build/powerlifting_app
```

On Windows with a multi-config generator, the executable may be under `build/Debug/powerlifting_app.exe` or `build/Release/powerlifting_app.exe`.

Open the app at:

```text
http://localhost:8080
```

The app creates `data/profile.json`, `data/macros.json`, and `data/lifts.json` at runtime. These files are intentionally ignored by Git so local training history is not committed.

## API

- `GET /api/profile`
- `POST /api/profile`
- `GET /api/macros`
- `POST /api/macros`
- `GET /api/lifts`
- `GET /api/lifts?lift=squat`
- `POST /api/lifts`
- `GET /api/scores?bodyweightKg=93&sex=male&totalKg=600`
- `GET /api/dashboard`

## Existing GitHub Repository Workflow

Because the repository already exists, sync it before adding these files:

```bash
git clone <existing-repo-url>
cd <existing-repo-folder>
git pull origin main
git checkout -b feature/initial-app
```

Copy or move the project files into the repository, preserving any existing license or repository-specific files. If the repository already has a `README.md` or `.gitignore`, merge this content into the existing files instead of replacing them.

Then commit and push the feature branch:

```bash
git status
git add CMakeLists.txt include src frontend data/.gitkeep tests .gitignore README.md
git commit -m "Add initial powerlifting tracker app"
git push -u origin feature/initial-app
```

Open a pull request from `feature/initial-app` into `main` on GitHub.

If you are the only person working on the repository and want to push straight to `main`, use this after syncing:

```bash
git checkout main
git pull origin main
git add CMakeLists.txt include src frontend data/.gitkeep tests .gitignore README.md
git commit -m "Add initial powerlifting tracker app"
git push origin main
```

## Formula Notes

Wilks uses the 2020 polynomial coefficients with a `600 / polynomial(bodyweight)` coefficient. DOTS uses the sex-specific fourth-order polynomial coefficient and multiplies it by the lifted total.
=======
# Powerlifting-Tracker
This is a tool that logs daily nutritional macros, calculates strength metrics (like a Wilks score, or Dots ), and visualizes Squat,  bench press and Deadlift progression over time
<br>
this web app helps the powerlifters grow 
>>>>>>> c5a7e82c592cd5f7f982bf48aa4e9061b09f7fa6
