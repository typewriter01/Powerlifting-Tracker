const liftColors = {
  squat: "#d1495b",
  bench: "#277da1",
  deadlift: "#43aa8b",
};

let chart;

function today() {
  return new Date().toISOString().slice(0, 10);
}

async function api(path, options = {}) {
  const response = await fetch(path, {
    headers: { "Content-Type": "application/json" },
    ...options,
  });
  if (!response.ok) {
    const payload = await response.json().catch(() => ({}));
    throw new Error(payload.error || "Request failed");
  }
  return response.json();
}

function formDataAsObject(form) {
  return Object.fromEntries(new FormData(form).entries());
}

function asNumberFields(object, fields) {
  fields.forEach((field) => {
    object[field] = Number(object[field] || 0);
  });
  return object;
}

function filterByDate(logs) {
  const from = document.querySelector("#fromDate").value;
  const to = document.querySelector("#toDate").value;
  return logs.filter((log) => (!from || log.date >= from) && (!to || log.date <= to));
}

function renderChart(logs) {
  const filtered = filterByDate(logs).sort((a, b) => a.date.localeCompare(b.date));
  const labels = [...new Set(filtered.map((log) => log.date))];
  const datasets = ["squat", "bench", "deadlift"].map((lift) => ({
    label: lift[0].toUpperCase() + lift.slice(1),
    borderColor: liftColors[lift],
    backgroundColor: liftColors[lift],
    tension: 0.2,
    data: labels.map((date) => {
      const entries = filtered.filter((log) => log.date === date && log.lift === lift);
      return entries.length ? Math.max(...entries.map((log) => log.weightKg)) : null;
    }),
  }));

  const config = {
    type: "line",
    data: { labels, datasets },
    options: {
      responsive: true,
      interaction: { mode: "index", intersect: false },
      scales: {
        y: { title: { display: true, text: "Weight lifted (kg)" }, beginAtZero: true },
      },
    },
  };

  if (chart) {
    chart.data = config.data;
    chart.update();
  } else {
    chart = new Chart(document.querySelector("#progressChart"), config);
  }
}

async function refresh() {
  const [profile, dashboard, lifts] = await Promise.all([
    api("/api/profile"),
    api("/api/dashboard"),
    api("/api/lifts"),
  ]);

  const profileForm = document.querySelector("#profileForm");
  profileForm.bodyweightKg.value = profile.bodyweightKg;
  profileForm.sex.value = profile.sex;
  profileForm.age.value = profile.age;

  document.querySelector("#wilksScore").textContent = dashboard.wilks.toFixed(1);
  document.querySelector("#dotsScore").textContent = dashboard.dots.toFixed(1);
  document.querySelector("#totalKg").textContent = `${dashboard.totalKg.toFixed(1)} kg`;
  document.querySelector("#squatPr").textContent = `${dashboard.prs.squat.toFixed(1)} kg`;
  document.querySelector("#benchPr").textContent = `${dashboard.prs.bench.toFixed(1)} kg`;
  document.querySelector("#deadliftPr").textContent = `${dashboard.prs.deadlift.toFixed(1)} kg`;
  document.querySelector("#avgCalories").textContent = dashboard.weeklyMacroAverage.calories.toFixed(0);
  renderChart(lifts);
}

document.querySelectorAll('input[type="date"]').forEach((input) => {
  if (!input.value && !["fromDate", "toDate"].includes(input.id)) {
    input.value = today();
  }
});

document.querySelector("#profileForm").addEventListener("submit", async (event) => {
  event.preventDefault();
  const payload = asNumberFields(formDataAsObject(event.currentTarget), ["bodyweightKg", "age"]);
  await api("/api/profile", { method: "POST", body: JSON.stringify(payload) });
  await refresh();
});

document.querySelector("#macroForm").addEventListener("submit", async (event) => {
  event.preventDefault();
  const payload = asNumberFields(formDataAsObject(event.currentTarget), [
    "calories",
    "proteinG",
    "carbsG",
    "fatG",
  ]);
  await api("/api/macros", { method: "POST", body: JSON.stringify(payload) });
  event.currentTarget.reset();
  event.currentTarget.date.value = today();
  await refresh();
});

document.querySelector("#liftForm").addEventListener("submit", async (event) => {
  event.preventDefault();
  const payload = asNumberFields(formDataAsObject(event.currentTarget), ["weightKg", "reps", "rpe"]);
  await api("/api/lifts", { method: "POST", body: JSON.stringify(payload) });
  event.currentTarget.reset();
  event.currentTarget.date.value = today();
  event.currentTarget.reps.value = 1;
  await refresh();
});

document.querySelector("#applyFilters").addEventListener("click", refresh);

refresh().catch((error) => {
  console.error(error);
  alert(error.message);
});

