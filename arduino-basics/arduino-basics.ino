const uint8_t SENSOR_PIN = A0;

const uint8_t LED_PIN = 9;

const uint8_t BUZZER_PIN = 8;

const uint32_t SAMPLE_PERIOD_MS = 250;

const uint32_t SERIAL_BAUD = 9600;

const uint8_t FILTER_SIZE = 8;

const float TEMP_ON_C  = 40.0;
const float TEMP_OFF_C = 45.0;

const float CAL_V1 = 1.0;
const float CAL_T1 = 0.0;
const float CAL_V2 = 4.0;
const float CAL_T2 = 100.0;

const int RAW_MIN_VALID = 5;
const int RAW_MAX_VALID = 1018;

unsigned long lastSampleMs = 0;

int filterBuf[FILTER_SIZE];

uint8_t filterIdx = 0;

long filterSum = 0;

bool filterPrimed = false;

bool heaterOn = false;

float rawToVoltage(int raw) {
  return raw * (5.0f / 1023.0f);
}

float calibrate(float voltage) {
  return CAL_T1 + (voltage - CAL_V1) * (CAL_T2 - CAL_T1) / (CAL_V2 - CAL_V1);
}

bool rawIsValid(int raw) {
  return raw > RAW_MIN_VALID && raw < RAW_MAX_VALID;
}

float updateFilter(int raw) {
  if (!filterPrimed) {
    for (uint8_t i = 0; i < FILTER_SIZE; i++) {
      filterBuf[i] = raw;
    }
    filterSum = (long)raw * FILTER_SIZE;
    filterPrimed = true;
    filterIdx = 0;
  }

  filterSum -= filterBuf[filterIdx];
  filterBuf[filterIdx] = raw;
  filterSum += raw;

  filterIdx = (filterIdx + 1) % FILTER_SIZE;

  return (float)filterSum / (float)FILTER_SIZE;
}

void updateHeater(float temperatureC) {
  if (temperatureC < TEMP_ON_C) {
    heaterOn = true;
  } else if (temperatureC > TEMP_OFF_C) {
    heaterOn = false;
  }

  digitalWrite(LED_PIN, heaterOn ? HIGH : LOW);
  if (heaterOn) {
    tone(BUZZER_PIN, 1000);
  } else {
    noTone(BUZZER_PIN);
  }
}

void safeShutdown() {
  heaterOn = false;
  digitalWrite(LED_PIN, LOW);
  noTone(BUZZER_PIN);
}

void setup() {
  Serial.begin(SERIAL_BAUD);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.println(F("time_ms,raw,voltage,temp_c,heater,sensor_ok"));
}

void loop() {
  unsigned long now = millis();

  if (now - lastSampleMs < SAMPLE_PERIOD_MS) {
    return;
  }
  lastSampleMs = now;

  int raw = analogRead(SENSOR_PIN);
  bool sensorOk = rawIsValid(raw);

  float filteredRaw = updateFilter(raw);
  float voltage = rawToVoltage(filteredRaw);
  float tempC = calibrate(voltage);

  if (sensorOk) {
    updateHeater(tempC);
  } else {
    safeShutdown();
  }

  Serial.print(now);                Serial.print(',');
  Serial.print(raw);                Serial.print(',');
  Serial.print(voltage, 3);         Serial.print(',');
  Serial.print(tempC, 2);           Serial.print(',');
  Serial.print(heaterOn ? 1 : 0);   Serial.print(',');
  Serial.println(sensorOk ? 1 : 0);
}
