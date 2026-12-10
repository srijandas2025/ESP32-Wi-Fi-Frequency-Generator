#include <WiFi.h>
#include <WebServer.h>
#include <math.h>

// =====================================
// WIFI CONFIGURATION
// =====================================

const char* ssid = "ESP32_FREQUENCY_LAB";
const char* password = "12345678";

WebServer server(80);

// =====================================
// PWM CONFIGURATION
// =====================================

int selectedPin = 18;

uint32_t frequency = 1000;

float dutyCycle = 50.0;

uint8_t resolution = 8;

bool outputEnabled = false;

const uint32_t MAX_FREQUENCY = 40000000;

// Safe output GPIO list for classic ESP32
const int validPins[] = {
  4, 13, 14, 16, 17,
  18, 19, 21, 22, 23,
  25, 26, 27, 32, 33
};

bool isValidPin(int pin) {

  for (int p : validPins) {
    if (p == pin) return true;
  }

  return false;
}

// =====================================
// CALCULATE PWM RESOLUTION
// =====================================

uint8_t calculateResolution(uint32_t freq) {

  uint8_t bits = 1;

  while (bits < 14) {

    uint32_t requiredClock =
      freq * (1UL << (bits + 1));

    if (requiredClock > 80000000UL)
      break;

    bits++;
  }

  return bits;
}

// =====================================
// GENERATE PWM
// =====================================

bool applyPWM() {

  ledcDetach(selectedPin);

  if (!outputEnabled) {
    pinMode(selectedPin, OUTPUT);
    digitalWrite(selectedPin, LOW);
    return true;
  }

  resolution = calculateResolution(frequency);

  if (!ledcAttach(selectedPin, frequency, resolution)) {
    outputEnabled = false;
    pinMode(selectedPin, OUTPUT);
    digitalWrite(selectedPin, LOW);
    return false;
  }

  uint32_t maxDuty =
    (1UL << resolution) - 1;

  uint32_t dutyValue =
    (uint32_t)round(
      (dutyCycle / 100.0) * maxDuty
    );

  ledcWrite(selectedPin, dutyValue);

  return true;
}

// =====================================
// HTML DASHBOARD
// =====================================

const char webpage[] PROGMEM = R"rawliteral(

<!DOCTYPE html>
<html>

<head>

<meta name="viewport"
content="width=device-width, initial-scale=1">

<title>ESP32 Frequency Lab</title>

<style>

body {
  background: #101827;
  color: white;
  font-family: Arial;
  text-align: center;
  margin: 0;
  padding: 20px;
}

.card {
  background: #1e293b;
  padding: 22px;
  margin: 15px auto;
  border-radius: 15px;
  max-width: 450px;
}

h1 {
  color: #38bdf8;
}

input, select, button {
  width: 100%;
  padding: 12px;
  margin-top: 12px;
  border-radius: 8px;
  border: none;
  box-sizing: border-box;
  font-size: 16px;
}

button {
  background: #0284c7;
  color: white;
  font-weight: bold;
  cursor: pointer;
}

.stop {
  background: #dc2626;
}

.value {
  color: #38bdf8;
  font-size: 26px;
  font-weight: bold;
}

label {
  display: block;
  text-align: left;
  margin-top: 18px;
}

</style>

</head>

<body>

<h1>ESP32 FREQUENCY LAB</h1>

<p>Wi-Fi PWM Signal Generator</p>

<div class="card">

<h2>GPIO Selection</h2>

<select id="pin">

<option value="4">GPIO 4</option>
<option value="13">GPIO 13</option>
<option value="14">GPIO 14</option>
<option value="16">GPIO 16</option>
<option value="17">GPIO 17</option>
<option value="18" selected>GPIO 18</option>
<option value="19">GPIO 19</option>
<option value="21">GPIO 21</option>
<option value="22">GPIO 22</option>
<option value="23">GPIO 23</option>
<option value="25">GPIO 25</option>
<option value="26">GPIO 26</option>
<option value="27">GPIO 27</option>
<option value="32">GPIO 32</option>
<option value="33">GPIO 33</option>

</select>

</div>


<div class="card">

<h2>Frequency Control</h2>

<input type="number"
id="freq"
value="1000"
min="1"
max="40000000">

<select id="unit">

<option value="1">Hz</option>
<option value="1000">kHz</option>
<option value="1000000">MHz</option>

</select>

</div>


<div class="card">

<h2>Duty Cycle</h2>

<div class="value" id="dutyValue">50%</div>

<input type="range"
id="duty"
min="0"
max="100"
value="50"
oninput="dutyValue.innerText=this.value+'%'">

</div>


<div class="card">

<button onclick="startPWM()">
START GENERATOR
</button>

<button class="stop" onclick="stopPWM()">
STOP GENERATOR
</button>

</div>


<div class="card">

<h2>Generator Status</h2>

<p id="status">Disconnected</p>

<p>GPIO: <span class="value" id="currentPin">18</span></p>

<p>Frequency: <span class="value" id="currentFreq">1000 Hz</span></p>

<p>Duty: <span class="value" id="currentDuty">50%</span></p>

<p>Resolution: <span class="value" id="currentRes">-</span></p>

</div>


<script>

async function startPWM() {

  let pin = document.getElementById("pin").value;

  let freq =
    Number(document.getElementById("freq").value) *
    Number(document.getElementById("unit").value);

  let duty = document.getElementById("duty").value;

  if (!Number.isSafeInteger(freq) ||
      freq < 1 || freq > 40000000) {

    alert("Frequency must be between 1 Hz and 40 MHz");
    return;
  }

  document.getElementById("status").innerText =
    "Applying settings...";

  try {

    let response = await fetch(
      `/set?pin=${pin}&freq=${freq}&duty=${duty}`
    );

    let result = await response.json();

    document.getElementById("status").innerText =
      result.status;

    document.getElementById("currentPin").innerText =
      result.pin;

    document.getElementById("currentFreq").innerText =
      result.frequency + " Hz";

    document.getElementById("currentDuty").innerText =
      result.duty + "%";

    document.getElementById("currentRes").innerText =
      result.resolution + " bit";

  } catch(error) {

    document.getElementById("status").innerText =
      "Connection error";

  }

}


async function stopPWM() {

  let response = await fetch("/stop");

  let result = await response.json();

  document.getElementById("status").innerText =
    result.status;

}


</script>

</body>
</html>

)rawliteral";

// =====================================
// WEB SERVER ROUTES
// =====================================

void handleRoot() {

  server.send_P(
    200,
    "text/html",
    webpage
  );

}


// SET PWM PARAMETERS

void handleSet() {

  if (!server.hasArg("pin") ||
      !server.hasArg("freq") ||
      !server.hasArg("duty")) {

    server.send(400, "text/plain", "Missing parameters");
    return;
  }

  int newPin = server.arg("pin").toInt();

  uint32_t newFreq = strtoul(
    server.arg("freq").c_str(),
    nullptr,
    10
  );

  float newDuty = server.arg("duty").toFloat();

  if (!isValidPin(newPin) ||
      newFreq < 1 ||
      newFreq > MAX_FREQUENCY ||
      newDuty < 0 ||
      newDuty > 100) {

    server.send(400, "text/plain", "Invalid parameters");
    return;
  }

  if (selectedPin != newPin) {
    ledcDetach(selectedPin);
    pinMode(selectedPin, OUTPUT);
    digitalWrite(selectedPin, LOW);
  }

  selectedPin = newPin;
  frequency = newFreq;
  dutyCycle = newDuty;

  outputEnabled = true;

  bool success = applyPWM();

  String status = success ? "PWM RUNNING" : "PWM FAILED";

  String json = "{";

  json += "\"status\":\"" + status + "\",";
  json += "\"pin\":" + String(selectedPin) + ",";
  json += "\"frequency\":" + String(frequency) + ",";
  json += "\"duty\":" + String(dutyCycle, 2) + ",";
  json += "\"resolution\":" + String(resolution);

  json += "}";

  server.send(
    success ? 200 : 500,
    "application/json",
    json
  );

}


// STOP PWM

void handleStop() {

  outputEnabled = false;

  applyPWM();

  server.send(
    200,
    "application/json",
    "{\"status\":\"OUTPUT STOPPED\"}"
  );

}


// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(115200);

  pinMode(selectedPin, OUTPUT);
  digitalWrite(selectedPin, LOW);

  WiFi.mode(WIFI_AP);

  WiFi.softAP(
    ssid,
    password
  );

  Serial.println();
  Serial.println("==============================");
  Serial.println(" ESP32 FREQUENCY LAB");
  Serial.println("==============================");

  Serial.print("WiFi IP: ");
  Serial.println(WiFi.softAPIP());

  Serial.println("Connect to ESP32_FREQUENCY_LAB");

  server.on("/", handleRoot);

  server.on("/set", handleSet);

  server.on("/stop", handleStop);

  server.begin();

  Serial.println("Web Server Started");

}


// =====================================
// LOOP
// =====================================

void loop() {

  server.handleClient();

}
