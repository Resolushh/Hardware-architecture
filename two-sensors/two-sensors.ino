unsigned long lastA = 0, lastB = 0, highSince = 0;
int rawA = 0;
bool alarmB = false;

void setup() {
  pinMode(2, INPUT);
  pinMode(8, OUTPUT);
  Serial.begin(115200);
  Serial.print(F("time_ms,raw_a,voltage_a,alarm_b,sensor_a_ok"));
#ifdef TELEMETRY_DIAGNOSTICS
  Serial.print(F(",b_stuck"));
#endif
  Serial.println();
  rawA = analogRead(A0);
  lastA = lastB = millis();
}

void loop() {
  const unsigned long now = millis();
  if (now - lastA >= 500) {
    lastA += 500;
    rawA = analogRead(A0);
  }
  if (now - lastB < 50) return;
  lastB += 50;
  const bool previous = alarmB;
  alarmB = digitalRead(2) == HIGH;
  if (alarmB && !previous) {
    highSince = lastB;
    tone(8, 1000);
  } else if (!alarmB && previous) {
    noTone(8);
  }
  Serial.print(lastB);
  Serial.print(',');
  Serial.print(rawA);
  Serial.print(',');
  Serial.print(rawA * 5.0f / 1023, 4);
  Serial.print(',');
  Serial.print(alarmB);
  Serial.print(',');
  Serial.print(rawA > 0 && rawA < 1023);
#ifdef TELEMETRY_DIAGNOSTICS
  Serial.print(',');
  Serial.print(alarmB && lastB - highSince >= 3000);
#endif
  Serial.println();
}
