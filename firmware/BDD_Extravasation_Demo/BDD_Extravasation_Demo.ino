#include <Wire.h>
#include <Adafruit_ADS1X15.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_MLX90614.h>
#include "driver/ledc.h"

// --- I2C & Display Settings ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1

Adafruit_ADS1115 ads;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Adafruit_MLX90614 mlx = Adafruit_MLX90614();

// --- Hardware Pins ---
const int PIN_1 = 4;   // 0-degree static wave
const int PIN_2 = 18;  // 90-degree static wave
const int PIN_3 = 23;  // 0-degree static baseline
const int PIN_13 = 13; // LED Alarm pin
const int PIN_12 = 12; // Buzzer pin

// --- Extravasation Detection Thresholds ---
const float VOLTAGE_NOISE_MARGIN = 0.1;   // 100mV deviation threshold
const float TEMP_NOISE_MARGIN = 0.5;      // 0.5C deviation threshold

// --- System State Machine ---
enum SystemState {
  CALIBRATING,
  MONITORING,
  ALERTING
};
SystemState currentState = CALIBRATING;

// --- Timing & Calibration Variables ---
unsigned long stateStartTime = 0;
unsigned long lastSampleTime = 0;

float sumA0 = 0.0, sumA1 = 0.0, sumMLX = 0.0;
int sampleCount = 0;
float avgA0 = 0.0, avgA1 = 0.0, avgMLX = 0.0;

void setup() {
  pinMode(PIN_13, OUTPUT);
  pinMode(PIN_12, OUTPUT);
  digitalWrite(PIN_13, HIGH);
  digitalWrite(PIN_12, LOW);

  Wire.begin(21, 22);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  ads.begin(0x48, &Wire);
  ads.setGain(GAIN_ONE); // +/- 4.096V range
  mlx.begin();

  // Configure LEDC Timers for 50 kHz Square Waves (Demodulation Clocks)
  ledc_timer_config_t ledc_timer = {
      .speed_mode = LEDC_LOW_SPEED_MODE,
      .duty_resolution = LEDC_TIMER_8_BIT,
      .timer_num = LEDC_TIMER_0,
      .freq_hz = 50000,
      .clk_cfg = LEDC_AUTO_CLK
  };
  ledc_timer_config(&ledc_timer);

  // Channel 0 (0-degree phase)
  ledc_channel_config_t ledc_channel_0 = {
      .gpio_num = PIN_1, .speed_mode = LEDC_LOW_SPEED_MODE, .channel = LEDC_CHANNEL_0,
      .intr_type = LEDC_INTR_DISABLE, .timer_sel = LEDC_TIMER_0, .duty = 128, .hpoint = 0
  };
  ledc_channel_config(&ledc_channel_0);

  // Channel 1 (90-degree phase shift)
  ledc_channel_config_t ledc_channel_1 = {
      .gpio_num = PIN_2, .speed_mode = LEDC_LOW_SPEED_MODE, .channel = LEDC_CHANNEL_1,
      .intr_type = LEDC_INTR_DISABLE, .timer_sel = LEDC_TIMER_0, .duty = 128, .hpoint = 64
  };
  ledc_channel_config(&ledc_channel_1);

  // Channel 2 (0-degree phase)
  ledc_channel_config_t ledc_channel_2 = {
      .gpio_num = PIN_3, .speed_mode = LEDC_LOW_SPEED_MODE, .channel = LEDC_CHANNEL_2,
      .intr_type = LEDC_INTR_DISABLE, .timer_sel = LEDC_TIMER_0, .duty = 128, .hpoint = 0
  };
  ledc_channel_config(&ledc_channel_2);

  stateStartTime = millis();
}

void loop() {
  unsigned long currentMillis = millis();

  // --- 1. SENSOR POLLING (2 Hz) ---
  if (currentState != ALERTING && (currentMillis - lastSampleTime >= 500)) {
    lastSampleTime = currentMillis;

    float vA0 = ads.computeVolts(ads.readADC_SingleEnded(0));
    float vA1 = ads.computeVolts(ads.readADC_SingleEnded(1));
    float objTemp = mlx.readObjectTempC();

    // -- STATE: CALIBRATING (0 to 60 Seconds) --
    if (currentState == CALIBRATING) {
      sumA0 += vA0;
      sumA1 += vA1;
      sumMLX += objTemp;
      sampleCount++;

      int secondsLeft = 60 - ((currentMillis - stateStartTime) / 1000);

      display.clearDisplay();
      display.setCursor(0, 0);
      display.print("CALIBRATING... ");
      display.print(secondsLeft);
      display.print("s");
      display.display();

      if (currentMillis - stateStartTime >= 60000) {
        avgA0 = sumA0 / sampleCount;
        avgA1 = sumA1 / sampleCount;
        avgMLX = sumMLX / sampleCount;
        currentState = MONITORING;
      }
    }

    // -- STATE: MONITORING (> 60 Seconds) --
    else if (currentState == MONITORING) {
      display.clearDisplay();
      display.setCursor(0, 0);
      display.print("MONITORING ACTIVE");
      display.display();

      // Extravasation logic: Bidirectional deviation trigger
      if ((abs(vA0 - avgA0) > VOLTAGE_NOISE_MARGIN) ||
          (abs(vA1 - avgA1) > VOLTAGE_NOISE_MARGIN) ||
          (abs(objTemp - avgMLX) > TEMP_NOISE_MARGIN)) {

        currentState = ALERTING;
        digitalWrite(PIN_13, HIGH);
        digitalWrite(PIN_12, HIGH);

        display.clearDisplay();
        display.setTextSize(2);
        display.setCursor(6, 15);
        display.print("Patient is");
        display.setCursor(18, 40);
        display.print("Critical");
        display.display();
      }
    }
  }
}
