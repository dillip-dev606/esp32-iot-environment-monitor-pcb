#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

// ================= WIFI =================
const char* ssid = "Wokwi-GUEST";
const char* password = "";

String firebaseURL =
"https://environment-monitoring-a0267-default-rtdb.firebaseio.com";

// ================= DHT22 =================
#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// ================= SENSORS =================
#define MQ2_PIN   34
#define AIR_PIN   35
#define DUST_PIN  32
#define NOISE_PIN 33

// ================= OUTPUTS =================
#define FAN_LED     18
#define ALARM_LED   19
#define BUZZER_LED  21
#define STATUS_LED  22

unsigned long lastUpload = 0;

// ==========================================
void connectWiFi()
{
  WiFi.begin(ssid, password);

  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

// ==========================================
void uploadEnvironmentData(
  float temperature,
  float humidity,
  int airQuality,
  int dustLevel,
  int noiseLevel,
  int smokeStatus,
  bool fanStatus,
  bool alertStatus)
{
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("WiFi Disconnected");
    return;
  }

  HTTPClient http;

  String url =
  firebaseURL + "/environment.json";

  String json = "{";
  json += "\"temperature\":" + String(temperature, 1) + ",";
  json += "\"humidity\":" + String(humidity, 1) + ",";
  json += "\"airQuality\":" + String(airQuality) + ",";
  json += "\"dustLevel\":" + String(dustLevel) + ",";
  json += "\"noiseLevel\":" + String(noiseLevel) + ",";
  json += "\"smokeStatus\":" + String(smokeStatus) + ",";
  json += "\"fanStatus\":" + String(fanStatus) + ",";
  json += "\"alertStatus\":" + String(alertStatus);
  json += "}";

  http.begin(url);
  http.addHeader("Content-Type", "application/json");

  int responseCode = http.PUT(json);

  Serial.print("Firebase Response: ");
  Serial.println(responseCode);

  http.end();
}

// ==========================================
void setup()
{
  Serial.begin(115200);

  dht.begin();

  pinMode(FAN_LED, OUTPUT);
  pinMode(ALARM_LED, OUTPUT);
  pinMode(BUZZER_LED, OUTPUT);
  pinMode(STATUS_LED, OUTPUT);

  connectWiFi();

  Serial.println("Environment Monitoring Controller Started");
}

// ==========================================
void loop()
{
  // ---------- Read Sensors ----------

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  int mq2Raw   = analogRead(MQ2_PIN);
  int airRaw   = analogRead(AIR_PIN);
  int dustRaw  = analogRead(DUST_PIN);
  int noiseRaw = analogRead(NOISE_PIN);

  int airQuality = map(airRaw, 0, 4095, 0, 100);
  int dustLevel  = map(dustRaw, 0, 4095, 0, 100);
  int noiseLevel = map(noiseRaw, 0, 4095, 0, 100);

  // ---------- Fan Logic ----------

  bool fanStatus = false;

  if (temperature > 35 || airQuality > 70)
  {
    fanStatus = true;
  }

  // ---------- Alert Logic ----------

  bool alertStatus = false;

  if (humidity > 80)
    alertStatus = true;

  if (dustLevel > 70)
    alertStatus = true;

  if (noiseLevel > 70)
    alertStatus = true;

  // Increased threshold to avoid false alerts
  if (mq2Raw > 3800)
    alertStatus = true;

  // ---------- Outputs ----------

  digitalWrite(FAN_LED, fanStatus);

  digitalWrite(ALARM_LED, alertStatus);

  digitalWrite(BUZZER_LED, alertStatus);

  // Blue LED ON when environment is safe
  digitalWrite(STATUS_LED, !alertStatus);

  // ---------- Serial Monitor ----------

  Serial.println("--------------------------------");

  Serial.print("Temperature : ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity : ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Air Quality : ");
  Serial.println(airQuality);

  Serial.print("Dust Level : ");
  Serial.println(dustLevel);

  Serial.print("Noise Level : ");
  Serial.println(noiseLevel);

  Serial.print("Gas Raw : ");
  Serial.println(mq2Raw);

  Serial.print("Fan Status : ");
  Serial.println(fanStatus);

  Serial.print("Alert Status : ");
  Serial.println(alertStatus);

  // ---------- Firebase Upload ----------

  if (millis() - lastUpload > 10000)
  {
    uploadEnvironmentData(
      temperature,
      humidity,
      airQuality,
      dustLevel,
      noiseLevel,
      mq2Raw,
      fanStatus,
      alertStatus
    );

    lastUpload = millis();

    Serial.println("Firebase Updated");
  }

  delay(2000);
}
