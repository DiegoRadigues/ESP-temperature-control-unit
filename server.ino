#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ROGNAC 2.4 GHz";
const char* password = "mimosa1828";

WebServer server(80);

// Simulated backend values
float currentTemperature = 21.8f;
float setpointValue = 22.0f;
int durationMinutes = 90;


unsigned long countdownStartMillis = 0;
unsigned long countdownDurationSeconds = 90UL * 60UL;

// HTML page stored directly in flash as a raw string.
// Important: use ASCII-safe text in source code.
// For the UI, "&deg;C" is used instead of the literal degree symbol.
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>ESP Control Panel</title>
  <style>
    :root {
      --bg: #0f172a;
      --panel: #111827;
      --card: #1e293b;
      --text: #e5e7eb;
      --muted: #94a3b8;
      --accent: #38bdf8;
      --accent-2: #22c55e;
      --warn: #f59e0b;
      --border: rgba(255,255,255,0.08);
      --shadow: 0 10px 30px rgba(0,0,0,0.28);
      --radius: 18px;
    }

    * { box-sizing: border-box; }

    html, body {
      margin: 0;
      padding: 0;
      font-family: Arial, Helvetica, sans-serif;
      background: linear-gradient(180deg, #0b1220 0%, #0f172a 100%);
      color: var(--text);
    }

    body {
      min-height: 100vh;
      padding: 16px;
    }

    .container {
      width: 100%;
      max-width: 1100px;
      margin: 0 auto;
    }

    .header {
      margin-bottom: 16px;
    }

    .title {
      margin: 0 0 6px 0;
      font-size: 1.6rem;
      font-weight: 700;
    }

    .subtitle {
      margin: 0;
      color: var(--muted);
      font-size: 0.95rem;
    }

    .grid {
      display: grid;
      grid-template-columns: repeat(12, 1fr);
      gap: 16px;
    }

    .card {
      grid-column: span 12;
      background: rgba(30, 41, 59, 0.9);
      border: 1px solid var(--border);
      border-radius: var(--radius);
      box-shadow: var(--shadow);
      padding: 18px;
    }

    .card h2 {
      margin: 0 0 14px 0;
      font-size: 1rem;
      font-weight: 700;
      color: #f8fafc;
    }

    .stat-value {
      font-size: 2.2rem;
      font-weight: 700;
      line-height: 1.1;
      margin-bottom: 6px;
    }

    .stat-unit {
      font-size: 1rem;
      color: var(--muted);
      font-weight: 500;
    }

    .small-note {
      color: var(--muted);
      font-size: 0.9rem;
    }

    .control-row {
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 12px;
      margin-bottom: 10px;
      flex-wrap: wrap;
    }

    .control-value {
      font-size: 1.1rem;
      font-weight: 700;
      color: var(--accent);
      min-width: 88px;
      text-align: right;
    }

    .slider-wrap {
      margin-top: 10px;
    }

        .setpoint-control {
      display: flex;
      align-items: center;
      gap: 10px;
    }

    .setpoint-control input[type="range"] {
      flex: 1;
    }

    .step-button {
      width: 40px;
      height: 40px;
      border: none;
      border-radius: 12px;
      background: linear-gradient(135deg, #334155, #475569);
      color: white;
      font-size: 1.3rem;
      font-weight: 700;
      cursor: pointer;
      flex: 0 0 auto;
    }

    .step-button:active {
      transform: translateY(1px);
    }

    input[type="range"] {
      width: 100%;
      appearance: none;
      height: 8px;
      border-radius: 999px;
      background: #334155;
      outline: none;
    }

    input[type="range"]::-webkit-slider-thumb {
      appearance: none;
      width: 22px;
      height: 22px;
      border-radius: 50%;
      background: var(--accent);
      border: 2px solid white;
      cursor: pointer;
    }

    input[type="range"]::-moz-range-thumb {
      width: 22px;
      height: 22px;
      border-radius: 50%;
      background: var(--accent);
      border: 2px solid white;
      cursor: pointer;
    }

    .timer {
      font-size: 2rem;
      font-weight: 700;
      letter-spacing: 1px;
      color: var(--warn);
    }

    .button-row {
      display: flex;
      align-items: center;
      gap: 12px;
      flex-wrap: wrap;
    }

    .set-button {
      border: none;
      border-radius: 14px;
      background: linear-gradient(135deg, #38bdf8, #0ea5e9);
      color: white;
      font-size: 1rem;
      font-weight: 700;
      padding: 14px 24px;
      cursor: pointer;
      min-width: 120px;
    }

    .status-badge {
      display: inline-flex;
      align-items: center;
      gap: 8px;
      font-size: 0.92rem;
      color: var(--muted);
      background: rgba(255,255,255,0.04);
      border: 1px solid var(--border);
      border-radius: 999px;
      padding: 10px 14px;
    }

    .dot {
      width: 10px;
      height: 10px;
      border-radius: 50%;
      background: var(--accent-2);
    }

    .chart-wrap {
      width: 100%;
      overflow-x: auto;
    }

    canvas {
      width: 100%;
      height: auto;
      display: block;
      border-radius: 12px;
      background: linear-gradient(180deg, rgba(255,255,255,0.02), rgba(255,255,255,0.01));
    }

    .legend {
      display: flex;
      gap: 18px;
      flex-wrap: wrap;
      margin-top: 12px;
      color: var(--muted);
      font-size: 0.9rem;
    }

    .legend-item {
      display: inline-flex;
      align-items: center;
      gap: 8px;
    }

    .legend-line {
      width: 18px;
      height: 3px;
      border-radius: 999px;
    }

    .legend-temp { background: #38bdf8; }
    .legend-hum { background: #22c55e; }

    .footer-note {
      margin-top: 12px;
      font-size: 0.88rem;
      color: var(--muted);
    }

    @media (min-width: 720px) {
      .span-4 { grid-column: span 4; }
      .span-6 { grid-column: span 6; }
      .span-12 { grid-column: span 12; }
    }
  </style>
</head>
<body>
  <div class="container">
    <div class="header">
      <h1 class="title">ESP Control Panel</h1>
      <p class="subtitle">Prototype Version 2.3 - Diego de Radiguès</p>
    </div>

    <div class="grid">
      <section class="card span-4">
        <h2>Current Temperature</h2>
        <div class="stat-value">
          <span id="currentTempValue">%CURRENT_TEMP%</span><span class="stat-unit"> &deg;C</span>
        </div>
        <div class="small-note"> </div>
      </section>

      <section class="card span-4">
        <h2>Setpoint</h2>
        <div class="control-row">
          <div class="small-note">Target temperature</div>
          <div class="control-value" id="setpointValue">%SETPOINT_TEXT%</div>
        </div>
        <div class="slider-wrap">
          <div class="setpoint-control">
            <button type="button" id="setpointMinus" class="step-button">-</button>
            <input id="setpointSlider" type="range" min="10" max="35" step="0.5" value="%SETPOINT%">
            <button type="button" id="setpointPlus" class="step-button">+</button>
          </div>
        </div>
      </section>

      <section class="card span-4">
        <h2>Duration</h2>
        <div class="control-row">
          <div class="small-note">Selected time</div>
          <div class="control-value" id="durationValue">%DURATION% min</div>
        </div>
        <div class="slider-wrap">
          <input id="durationSlider" type="range" min="0" max="240" step="15" value="%DURATION%">
        </div>
      </section>

      <section class="card span-6">
        <h2>Remaining Time</h2>
        <div class="timer" id="timerDisplay">%REMAINING_TIME%</div>
        <div class="small-note">Countdown is simulated in JavaScript</div>
      </section>

      <section class="card span-6">
        <h2>Apply Settings</h2>
        <div class="button-row">
          <button class="set-button" id="setButton">Set</button>
          <div class="status-badge">
            <span class="dot"></span>
            <span id="statusText">Ready</span>
          </div>
        </div>
        <div class="footer-note">
          Parameters are only sent when clicking <strong>Set</strong>.
        </div>
      </section>

      <section class="card span-12">
        <h2>Temperature and Humidity - Last 24 Hours</h2>
        <div class="chart-wrap">
          <canvas id="historyChart" width="1000" height="360"></canvas>
        </div>
        <div class="legend">
          <span class="legend-item">
            <span class="legend-line legend-temp"></span>
            Temperature (degC)
          </span>
          <span class="legend-item">
            <span class="legend-line legend-hum"></span>
            Humidity (%)
          </span>
        </div>
        <div class="footer-note">
          24 simulated hourly points. Structure is ready to be replaced by real ESP values.
        </div>
      </section>
    </div>
  </div>

  <script>
    const state = {
      currentTemperature: Number("%CURRENT_TEMP%"),
      setpoint: Number("%SETPOINT%"),
      durationMinutes: Number("%DURATION%"),
      remainingSeconds: Number("%REMAINING_SECONDS%")
    };

    const historyData = [
      { hour: "00:00", temperature: 20.8, humidity: 54 },
      { hour: "01:00", temperature: 20.5, humidity: 55 },
      { hour: "02:00", temperature: 20.2, humidity: 56 },
      { hour: "03:00", temperature: 19.9, humidity: 57 },
      { hour: "04:00", temperature: 19.7, humidity: 58 },
      { hour: "05:00", temperature: 19.8, humidity: 59 },
      { hour: "06:00", temperature: 20.1, humidity: 60 },
      { hour: "07:00", temperature: 20.9, humidity: 58 },
      { hour: "08:00", temperature: 21.8, humidity: 56 },
      { hour: "09:00", temperature: 22.4, humidity: 53 },
      { hour: "10:00", temperature: 23.1, humidity: 50 },
      { hour: "11:00", temperature: 23.7, humidity: 48 },
      { hour: "12:00", temperature: 24.2, humidity: 46 },
      { hour: "13:00", temperature: 24.7, humidity: 44 },
      { hour: "14:00", temperature: 25.0, humidity: 43 },
      { hour: "15:00", temperature: 24.8, humidity: 44 },
      { hour: "16:00", temperature: 24.1, humidity: 46 },
      { hour: "17:00", temperature: 23.3, humidity: 48 },
      { hour: "18:00", temperature: 22.7, humidity: 50 },
      { hour: "19:00", temperature: 22.2, humidity: 52 },
      { hour: "20:00", temperature: 21.9, humidity: 53 },
      { hour: "21:00", temperature: 21.5, humidity: 54 },
      { hour: "22:00", temperature: 21.2, humidity: 55 },
      { hour: "23:00", temperature: 21.0, humidity: 55 }
    ];

    const currentTempValueEl = document.getElementById("currentTempValue");
    const setpointSliderEl = document.getElementById("setpointSlider");
    const durationSliderEl = document.getElementById("durationSlider");
    const setpointMinusEl = document.getElementById("setpointMinus");
    const setpointPlusEl = document.getElementById("setpointPlus");
    const setpointValueEl = document.getElementById("setpointValue");
    const durationValueEl = document.getElementById("durationValue");
    const timerDisplayEl = document.getElementById("timerDisplay");
    const setButtonEl = document.getElementById("setButton");
    const statusTextEl = document.getElementById("statusText");
    const chartCanvasEl = document.getElementById("historyChart");
    const chartCtx = chartCanvasEl.getContext("2d");

    function initUI() {
      updateCurrentTemperatureFromState();
      updateSetpointDisplay();
      updateDurationDisplay();
      updateTimerDisplay();
      drawHistoryChart();
    }

    function updateCurrentTemperatureFromState() {
      currentTempValueEl.textContent = state.currentTemperature.toFixed(1);
    }

    function clampSetpoint(value) {
      if (value < 10) return 10;
      if (value > 35) return 35;
      return Math.round(value * 2) / 2;
    }

    function updateSetpointDisplay() {
      setpointValueEl.innerHTML = String(Number(state.setpoint).toFixed(1).replace(".0", "")) + " &deg;C";
    }

    function updateDurationDisplay() {
      const total = state.durationMinutes;
      const hours = Math.floor(total / 60);
      const minutes = total % 60;

      if (hours > 0 && minutes > 0) {
        durationValueEl.textContent = hours + " h " + minutes + " min";
      } else if (hours > 0) {
        durationValueEl.textContent = hours + " h";
      } else {
        durationValueEl.textContent = minutes + " min";
      }
    }

    function updateTimerDisplay() {
      timerDisplayEl.textContent = formatSecondsToHHMMSS(state.remainingSeconds);
    }

    function formatSecondsToHHMMSS(totalSeconds) {
      const safeSeconds = Math.max(0, totalSeconds);
      const hours = Math.floor(safeSeconds / 3600);
      const minutes = Math.floor((safeSeconds % 3600) / 60);
      const seconds = safeSeconds % 60;
      return [
        String(hours).padStart(2, "0"),
        String(minutes).padStart(2, "0"),
        String(seconds).padStart(2, "0")
      ].join(":");
    }

    setpointSliderEl.addEventListener("input", function() {
      state.setpoint = clampSetpoint(parseFloat(this.value));
      setpointSliderEl.value = state.setpoint;
      updateSetpointDisplay();
    });

    setpointMinusEl.addEventListener("click", function() {
      state.setpoint = clampSetpoint(state.setpoint - 0.5);
      setpointSliderEl.value = state.setpoint;
      updateSetpointDisplay();
    });

    setpointPlusEl.addEventListener("click", function() {
      state.setpoint = clampSetpoint(state.setpoint + 0.5);
      setpointSliderEl.value = state.setpoint;
      updateSetpointDisplay();
    });

    durationSliderEl.addEventListener("input", function() {
      state.durationMinutes = parseInt(this.value, 10);
      durationSliderEl.value = state.durationMinutes;
      updateDurationDisplay();
    });

    setButtonEl.addEventListener("click", function() {
      const payload = {
        setpoint: state.setpoint,
        duration: state.durationMinutes
      };

      statusTextEl.textContent = "Sending...";

      sendSettingsToESP(payload)
        .then(function(data) {
          if (typeof data.remainingSeconds !== "undefined") {
            state.remainingSeconds = Number(data.remainingSeconds);
          } else {
            state.remainingSeconds = state.durationMinutes * 60;
          }

          updateTimerDisplay();
          statusTextEl.textContent = "Settings applied";

          setTimeout(function() {
            statusTextEl.textContent = "Ready";
          }, 2000);
        })
        .catch(function(error) {
          console.error("Request error:", error);
          statusTextEl.textContent = "Send failed";
        });
    });

    function sendSettingsToESP(payload) {
      console.log("Data to send to ESP:", payload);

      return fetch("/set?setpoint=" + encodeURIComponent(payload.setpoint) +
                   "&duration=" + encodeURIComponent(payload.duration))
        .then(function(response) {
          return response.json();
        });
    }

    setInterval(function() {
      if (state.remainingSeconds > 0) {
        state.remainingSeconds -= 1;
        updateTimerDisplay();
      }
    }, 1000);

    function drawHistoryChart() {
      const ctx = chartCtx;
      const canvas = chartCanvasEl;
      const width = canvas.width;
      const height = canvas.height;

      const padding = { top: 24, right: 40, bottom: 42, left: 46 };
      const chartWidth = width - padding.left - padding.right;
      const chartHeight = height - padding.top - padding.bottom;

      ctx.clearRect(0, 0, width, height);

      ctx.fillStyle = "#182334";
      roundRect(ctx, 0, 0, width, height, 12, true, false);

      const temps = historyData.map(function(p) { return p.temperature; });
      const hums = historyData.map(function(p) { return p.humidity; });

      const tempMin = Math.min.apply(null, temps) - 1;
      const tempMax = Math.max.apply(null, temps) + 1;
      const humMin = Math.min.apply(null, hums) - 5;
      const humMax = Math.max.apply(null, hums) + 5;

      function xForIndex(i) {
        if (historyData.length === 1) return padding.left + chartWidth / 2;
        return padding.left + (i * chartWidth) / (historyData.length - 1);
      }

      function yForTemp(value) {
        const ratio = (value - tempMin) / (tempMax - tempMin || 1);
        return padding.top + chartHeight - ratio * chartHeight;
      }

      function yForHum(value) {
        const ratio = (value - humMin) / (humMax - humMin || 1);
        return padding.top + chartHeight - ratio * chartHeight;
      }

      ctx.strokeStyle = "rgba(255,255,255,0.10)";
      ctx.lineWidth = 1;

      for (let i = 0; i <= 5; i++) {
        const y = padding.top + (i * chartHeight) / 5;
        ctx.beginPath();
        ctx.moveTo(padding.left, y);
        ctx.lineTo(width - padding.right, y);
        ctx.stroke();
      }

      ctx.strokeStyle = "rgba(255,255,255,0.20)";
      ctx.beginPath();
      ctx.moveTo(padding.left, padding.top);
      ctx.lineTo(padding.left, height - padding.bottom);
      ctx.lineTo(width - padding.right, height - padding.bottom);
      ctx.stroke();

      ctx.fillStyle = "#94a3b8";
      ctx.font = "12px Arial";
      ctx.textAlign = "center";
      ctx.textBaseline = "top";

      for (let i = 0; i < historyData.length; i++) {
        if (i % 3 === 0 || i === historyData.length - 1) {
          const x = xForIndex(i);
          ctx.fillText(historyData[i].hour, x, height - padding.bottom + 8);
        }
      }

      drawSeries(ctx, historyData, xForIndex, yForTemp, "#38bdf8", "temperature");
      drawSeries(ctx, historyData, xForIndex, yForHum, "#22c55e", "humidity");
    }

    function drawSeries(ctx, data, xForIndex, yForValue, color, key) {
      ctx.strokeStyle = color;
      ctx.lineWidth = 2.5;
      ctx.beginPath();

      data.forEach(function(point, i) {
        const x = xForIndex(i);
        const y = yForValue(point[key]);
        if (i === 0) ctx.moveTo(x, y);
        else ctx.lineTo(x, y);
      });

      ctx.stroke();

      ctx.fillStyle = color;
      data.forEach(function(point, i) {
        const x = xForIndex(i);
        const y = yForValue(point[key]);
        ctx.beginPath();
        ctx.arc(x, y, 3.2, 0, Math.PI * 2);
        ctx.fill();
      });
    }

    function roundRect(ctx, x, y, width, height, radius, fill, stroke) {
      ctx.beginPath();
      ctx.moveTo(x + radius, y);
      ctx.lineTo(x + width - radius, y);
      ctx.quadraticCurveTo(x + width, y, x + width, y + radius);
      ctx.lineTo(x + width, y + height - radius);
      ctx.quadraticCurveTo(x + width, y + height, x + width - radius, y + height);
      ctx.lineTo(x + radius, y + height);
      ctx.quadraticCurveTo(x, y + height, x, y + height - radius);
      ctx.lineTo(x, y + radius);
      ctx.quadraticCurveTo(x, y, x + radius, y);
      ctx.closePath();
      if (fill) ctx.fill();
      if (stroke) ctx.stroke();
    }

    initUI();
  </script>
</body>
</html>
)rawliteral";

void handleRoot() {
  String page = INDEX_HTML;

  page.replace("%CURRENT_TEMP%", htmlProcessor("CURRENT_TEMP"));
  page.replace("%SETPOINT%", htmlProcessor("SETPOINT"));
  page.replace("%SETPOINT_TEXT%", htmlProcessor("SETPOINT_TEXT"));
  page.replace("%DURATION%", htmlProcessor("DURATION"));
  page.replace("%REMAINING_SECONDS%", htmlProcessor("REMAINING_SECONDS"));
  page.replace("%REMAINING_TIME%", htmlProcessor("REMAINING_TIME"));

  server.send(200, "text/html", page);
}

void handleSet() {
  if (server.hasArg("setpoint")) {
    setpointValue = server.arg("setpoint").toFloat();
  }

  if (server.hasArg("duration")) {
    durationMinutes = server.arg("duration").toInt();
  }

  countdownDurationSeconds = (unsigned long)durationMinutes * 60UL;
  countdownStartMillis = millis();

  Serial.println("Received settings:");
  Serial.print("setpoint = ");
  Serial.println(setpointValue);
  Serial.print("duration = ");
  Serial.println(durationMinutes);
  Serial.print("remainingSeconds = ");
  Serial.println(getRemainingSeconds());

  String json = "{";
  json += "\"ok\":true,";
  json += "\"setpoint\":" + String(setpointValue, 1) + ",";
  json += "\"duration\":" + String(durationMinutes) + ",";
  json += "\"remainingSeconds\":" + String(getRemainingSeconds());
  json += "}";

  server.send(200, "application/json", json);
}

String formatHHMMSS(unsigned long totalSeconds) {
  unsigned long hours = totalSeconds / 3600UL;
  unsigned long minutes = (totalSeconds % 3600UL) / 60UL;
  unsigned long seconds = totalSeconds % 60UL;

  char buffer[16];
  snprintf(buffer, sizeof(buffer), "%02lu:%02lu:%02lu", hours, minutes, seconds);
  return String(buffer);
}

unsigned long getRemainingSeconds() {
  if (countdownDurationSeconds == 0) {
    return 0;
  }

  unsigned long elapsedSeconds = (millis() - countdownStartMillis) / 1000UL;

  if (elapsedSeconds >= countdownDurationSeconds) {
    return 0;
  }

  return countdownDurationSeconds - elapsedSeconds;
}

String htmlProcessor(const String& var) {
  if (var == "CURRENT_TEMP") {
    return String(currentTemperature, 1);
  }
  if (var == "SETPOINT") {
    return String(setpointValue, 1);
  }
  if (var == "SETPOINT_TEXT") {
    String s = String(setpointValue, 1);
    if (s.endsWith(".0")) s = s.substring(0, s.length() - 2);
    return s + " &deg;C";
  }
  if (var == "DURATION") {
    return String(durationMinutes);
  }
  if (var == "REMAINING_SECONDS") {
    return String(getRemainingSeconds());
  }
  if (var == "REMAINING_TIME") {
    return formatHHMMSS(getRemainingSeconds());
  }
  return String();
}


void setup() {
  Serial.begin(115200);
  delay(1000);

  countdownStartMillis = millis();

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/set", handleSet);

  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}