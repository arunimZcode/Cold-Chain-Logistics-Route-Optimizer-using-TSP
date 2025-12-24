#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP_Mail_Client.h>

// WiFi
#define WIFI_SSID "A's Galaxy M12"
#define WIFI_PASSWORD "nwxm6282"

// Email
#define SMTP_HOST "smtp.gmail.com"
#define SMTP_PORT 465
#define AUTHOR_EMAIL "arunima.school82@gmail.com"
#define AUTHOR_PASSWORD "isvk mezl qirq hbky"
#define RECIPIENT_EMAIL "arunima.school82@gmail.com"

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Pins
#define TRIG_PIN 14
#define ECHO_PIN 27
#define BUZZER_PIN 12
#define VIBRATION_PIN 13
#define LDR_PIN 34
#define PULSE_PIN 35
#define BUTTON_PIN 33
#define IR_SENSOR_PIN 25
#define SMOKE_SENSOR_PIN 26
#define RAIN_SENSOR_PIN 19

// State
bool emailSent = false;
bool lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

float readUltrasonic() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;
  return duration * 0.034 / 2.0;
}

String getBrightness() {
  int total = 0;
  for (int i = 0; i < 10; i++) {
    total += analogRead(LDR_PIN);
    delay(10);
  }
  int average = total / 10;

  if (average > 2500) return "Dark";
  else if (average > 1800) return "Slightly Dark";
  else return "Bright";
}

int getPulse() {
  int raw = analogRead(PULSE_PIN);
  return map(raw, 0, 4095, 60, 120);
}

String getIRStatus() {
  int val = digitalRead(IR_SENSOR_PIN);
  return (val == LOW) ? "Object Detected" : "No Object";
}

String getRainStatus() {
  int val = digitalRead(RAIN_SENSOR_PIN);
  return (val == LOW) ? "Rain Detected" : "No Rain";
}

String getSmokeStatus() {
  int val = analogRead(SMOKE_SENSOR_PIN);
  if (val > 3000) return "Heavy Smoke";
  else if (val > 1800) return "Moderate Smoke";
  else return "Air Clean";
}

void sendAlertEmail(float distance, float lat, float lng, String brightness, int pulse, String ir, String rain, String smoke, bool isEmergency) {
  SMTPSession smtp;
  SMTP_Message message;

  message.sender.name = "Smart Assistant";
  message.sender.email = AUTHOR_EMAIL;
  message.subject = isEmergency ? "EMERGENCY ALERT" : "Alert Report";
  message.addRecipient("Caretaker", RECIPIENT_EMAIL);

  String msg = isEmergency ? "Emergency triggered manually!\n\n" : "Sensor Alert Triggered!\n\n";
  msg += "1. Distance: " + String(distance, 1) + " cm\n";
  msg += "2. Latitude: " + String(lat, 4) + "\n";
  msg += "3. Longitude: " + String(lng, 4) + "\n";
  msg += "4. Brightness: " + brightness + "\n";
  msg += "5. Pulse: " + String(pulse) + " BPM\n";
  msg += "6. IR Sensor: " + ir + "\n";
  msg += "7. Rain Sensor: " + rain + "\n";
  msg += "8. Smoke Sensor: " + smoke;

  message.text.content = msg.c_str();
  message.text.charSet = "utf-8";
  message.text.transfer_encoding = Content_Transfer_Encoding::enc_7bit;

  Session_Config config;
  config.server.host_name = SMTP_HOST;
  config.server.port = SMTP_PORT;
  config.login.email = AUTHOR_EMAIL;
  config.login.password = AUTHOR_PASSWORD;
  config.login.user_domain = "";

  smtp.debug(1);
  if (!smtp.connect(&config, true)) {
    Serial.println("Email Connect Failed: " + smtp.errorReason());
    return;
  }

  if (!MailClient.sendMail(&smtp, &message)) {
    Serial.println("Send Failed: " + smtp.errorReason());
  } else {
    Serial.println("Email sent successfully!");
  }

  smtp.closeSession();
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(VIBRATION_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(IR_SENSOR_PIN, INPUT);
  pinMode(RAIN_SENSOR_PIN, INPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
    while (true);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.println("Connecting WiFi...");
  display.display();

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("WiFi Connected");
  display.display();
  delay(1000);
}

void loop() {
  float distance = readUltrasonic();
  float lat = 12.9152;
  float lng = 77.5057;
  bool tooClose = (distance > 0 && distance < 10);

  String brightness = getBrightness();
  int pulse = getPulse();
  String ir = getIRStatus();
  String rain = getRainStatus();
  String smoke = getSmokeStatus();

  bool currentButtonState = digitalRead(BUTTON_PIN);
  if (currentButtonState != lastButtonState) lastDebounceTime = millis();

  bool emergencyTriggered = false;
  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (currentButtonState == LOW && lastButtonState == HIGH && !emailSent) {
      emergencyTriggered = true;
      sendAlertEmail(distance, lat, lng, brightness, pulse, ir, rain, smoke, true);
      emailSent = true;
    }
  }
  lastButtonState = currentButtonState;

  // Trigger buzzer/vibration for obstacles only
  digitalWrite(BUZZER_PIN, tooClose);
  digitalWrite(VIBRATION_PIN, tooClose);

  // OLED display
  display.clearDisplay();
  display.setCursor(0, 0);
  if (distance > 0)
    display.printf("Dist: %.1fcm\n", distance);
  else
    display.println("Dist: N/A");

  display.printf("Light: %s\nPulse: %d BPM\n", brightness.c_str(), pulse);

  display.print("IR: "); display.println(ir);
  display.print("Rain: "); display.println(rain);
  display.print("Smoke: "); display.println(smoke);

  if (tooClose && ir == "Object Detected") {
    display.setTextSize(2);
    display.setCursor(0, 48);
    display.println("OBSTACLE");
    display.setTextSize(1);
  } else if (rain == "Rain Detected") {
    display.setCursor(0, 48);
    display.setTextSize(2);
    display.println("RAIN");
    display.setTextSize(1);
  } else if (smoke == "Heavy Smoke") {
    display.setCursor(0, 48);
    display.setTextSize(2);
    display.println("SMOKE");
    display.setTextSize(1);
  }

  display.display();

  // Auto alert when obstacle/rain/smoke detected
  if ((tooClose && ir == "Object Detected") || rain == "Rain Detected" || smoke == "Heavy Smoke") {
    if (!emailSent) {
      sendAlertEmail(distance, lat, lng, brightness, pulse, ir, rain, smoke, false);
      emailSent = true;
    }
  } else if (!emergencyTriggered) {
    emailSent = false;
  }

  delay(500);
}
