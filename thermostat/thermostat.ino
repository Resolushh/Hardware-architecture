constexpr byte N = 8;
int samples[N];
byte nextSample = 0, count = 0;
long sum = 0;
bool heater = false;
unsigned long last = 0;

void setup() {
  pinMode(9, OUTPUT);
  pinMode(8, OUTPUT);
  Serial.begin(115200);
  Serial.println(F("time_ms,raw,voltage,temp_c,heater,sensor_ok"));
  last = millis();
}

void loop() {
  if (millis() - last < 250) return;
  last += 250;
  const int raw = analogRead(A0);
  const bool ok = raw > 0 && raw < 1023;
  float voltage = raw * 5.0f / 1023;
  if (ok) {
    if (count == N) sum -= samples[nextSample];
    else ++count;
    samples[nextSample] = raw;
    sum += raw;
    nextSample = (nextSample + 1) % N;
    voltage = sum * 5.0f / (count * 1023.0f);
  } else {
    count = nextSample = 0;
    sum = 0;
  }
  const float temperature = (voltage - 1) * 100 / 3;
  const bool previous = heater;
  if (!ok || temperature > 45) heater = false;
  else if (temperature < 40) heater = true;
  digitalWrite(9, heater);
  if (heater != previous) {
    if (heater) tone(8, 1000);
    else noTone(8);
  }
  Serial.print(last);
  Serial.print(',');
  Serial.print(raw);
  Serial.print(',');
  Serial.print(voltage, 4);
  Serial.print(',');
  if (ok) Serial.print(temperature, 2);
  Serial.print(',');
  Serial.print(heater);
  Serial.print(',');
  Serial.println(ok);
}
