// npm install avr8js
// node simulate.cjs path/to/thermostat.hex path/to/two-sensors.hex
const fs = require('node:fs');
const path = require('node:path');
const assert = require('node:assert/strict');
const avr = require('avr8js');

function readHex(filename) {
  const flash = new Uint8Array(32768);
  for (const line of fs.readFileSync(filename, 'utf8').trim().split(/\r?\n/)) {
    const record = Buffer.from(line.slice(1), 'hex');
    if (record[3] === 0) {
      flash.set(record.subarray(4, 4 + record[0]), record.readUInt16BE(1));
    }
  }
  return new Uint16Array(flash.buffer);
}

function simulate(filename, duration, update) {
  const cpu = new avr.CPU(readHex(filename));
  const adc = new avr.AVRADC(cpu, avr.adcConfig);
  const gpioD = new avr.AVRIOPort(cpu, avr.portDConfig);
  new avr.AVRIOPort(cpu, avr.portBConfig);
  new avr.AVRTimer(cpu, avr.timer0Config);
  new avr.AVRTimer(cpu, avr.timer1Config);
  new avr.AVRTimer(cpu, avr.timer2Config);
  const serial = new avr.AVRUSART(cpu, avr.usart0Config, 16_000_000);
  let csv = '';
  serial.onByteTransmit = byte => { csv += String.fromCharCode(byte); };
  for (let ms = 0; ms <= duration; ms++) {
    const { voltage, alarm = false } = update(ms);
    adc.channelValues[0] = voltage;
    gpioD.setPin(2, alarm);
    while (cpu.cycles < (ms + 1) * 16000) {
      avr.avrInstruction(cpu);
      cpu.tick();
    }
  }
  return csv.trimEnd().replace(/\r/g, '') + '\n';
}

function rows(csv, step) {
  const values = csv.trim().split('\n').slice(1).map(line => line.split(','));
  const fieldCount = csv.split('\n')[0].split(',').length;
  values.forEach((row, i) => {
    assert.equal(Number(row[0]), step * (i + 1));
    assert.equal(row.length, fieldCount);
    assert.notEqual(row.at(-1), '');
  });
  return values;
}

const [thermostatHex, sensorsHex] = process.argv.slice(2);
const noise = [-9, 6, 12, -5, 7, -11, 3, -3];
const thermostat = simulate(thermostatHex, 35100, ms => {
  const t = ms / 1000;
  const sample = Math.floor(ms / 250);
  const variation = (noise[sample % noise.length] + (sample * 7 % 13 - 6) / 3) * .005;
  if (t >= 27 && t < 29) return { voltage: 0 };
  if (t >= 31 && t < 32) return { voltage: 5 };
  if (t >= 29) return { voltage: 2.15 + variation };
  if (t < 6) return { voltage: 2.16 + variation };
  if (t < 14) return { voltage: 2.16 + (t - 6) * .04 + variation };
  return { voltage: 2.48 - (t - 14) * .025 + variation };
});

const sensors = simulate(sensorsHex, 20020, ms => {
  const noiseIndex = Math.floor(ms / 500) % noise.length;
  return {
    voltage: ms >= 12000 && ms < 13500 ? 0 : 2.5 + noise[noiseIndex] * .005,
    alarm: (ms >= 4000 && ms < 6000) || (ms >= 10000 && ms < 16000),
  };
});

const thermostatRows = rows(thermostat, 250);
assert.equal(thermostatRows.length, 140);
assert(thermostatRows.some(r => r[1] === '0' && r[5] === '0'));
assert(thermostatRows.some(r => r[1] === '1023' && r[5] === '0'));
assert(thermostatRows.every(r => r[5] === '1' || r[4] === '0'));
assert(thermostatRows.some(r => r[5] === '1' && +r[3] < 40 && r[4] === '1'));
assert(thermostatRows.some(r => r[5] === '1' && +r[3] > 45 && r[4] === '0'));
const sensorsRows = rows(sensors, 50);
assert.equal(sensorsRows.length, 400);
assert(sensorsRows.some(r => r[3] === '1' && r[4] === '0' && r[5] === '1'));
assert(sensorsRows.some(r => r[3] === '1' && r[4] === '1' && r[5] === '0'));
assert(sensorsRows.some(r => r[3] === '1' && r[4] === '1' && r[5] === '1'));
fs.writeFileSync(path.join(__dirname, 'thermostat', 'telemetry.csv'), thermostat);
fs.writeFileSync(path.join(__dirname, 'two-sensors', 'diagnostics.csv'), sensors);
const assignmentCsv = sensors.trimEnd().split('\n')
  .map(line => line.slice(0, line.lastIndexOf(',')))
  .join('\n') + '\n';
fs.writeFileSync(path.join(__dirname, 'two-sensors', 'telemetry.csv'), assignmentCsv);
console.log('Проверены интервалы, пороги и реакции на отказ.');
