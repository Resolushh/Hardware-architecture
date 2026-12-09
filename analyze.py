import argparse
import csv
from pathlib import Path
from statistics import pstdev

import matplotlib.pyplot as plt


ROOT = Path(__file__).resolve().parent


def load(folder, filename="telemetry.csv"):
    with (ROOT / folder / filename).open(newline="", encoding="utf-8") as file:
        return list(csv.DictReader(file))


def plot_thermostat(rows, output="temperature.png"):
    time = [int(row["time_ms"]) / 1000 for row in rows]
    raw_temp = [
        (int(row["raw"]) * 5 / 1023 - 1) * 100 / 3 if row["sensor_ok"] == "1"
        else float("nan")
        for row in rows
    ]
    filtered = [float(row["temp_c"] or "nan") for row in rows]
    fig, (temp, state) = plt.subplots(
        2, 1, sharex=True, figsize=(9, 5), height_ratios=(3, 1), layout="constrained"
    )
    temp.plot(time, raw_temp, color="#888888", label="До фильтра")
    temp.plot(time, filtered, color="#146c94", label="Среднее по 8 отсчётам")
    for threshold in (40, 45):
        temp.axhline(threshold, linestyle="--", color="#a14132", label=f"{threshold} °C")
    temp.set_ylabel("Температура, °C")
    temp.legend(loc="upper left", ncols=2)
    state.step(time, [int(row["heater"]) for row in rows], where="post", label="Нагрев")
    state.step(
        time, [1 - int(row["sensor_ok"]) for row in rows],
        where="post", linestyle="--", label="Отказ датчика"
    )
    state.set(yticks=[0, 1], xlabel="Время, с")
    state.legend(loc="upper center", ncols=2)
    fig.savefig(ROOT / "thermostat" / output, dpi=150)
    plt.close(fig)

    steady = [row for row in rows if 2000 <= int(row["time_ms"]) <= 5750]
    raw = [int(row["raw"]) for row in steady]
    smooth = [float(row["voltage"]) * 1023 / 5 for row in steady]
    return pstdev(raw), pstdev(smooth), max(raw) - min(raw), max(smooth) - min(smooth)


def analyze_sensors(rows, diagnostics, output="sensors.png"):
    durations = [
        int(right["time_ms"]) - int(left["time_ms"])
        for left, right in zip(rows, rows[1:])
    ]
    alarm_share = sum(dt for row, dt in zip(rows, durations) if row["alarm_b"] == "1")
    alarm_share /= sum(durations)

    groups = {False: [], True: []}
    for row in rows:
        # Канал A обновляется раз в 500 мс. Промежуточные строки повторяют отсчёт.
        if int(row["time_ms"]) % 500 == 0 and row["sensor_a_ok"] == "1":
            groups[row["alarm_b"] == "1"].append(int(row["raw_a"]))

    time = [int(row["time_ms"]) / 1000 for row in rows]
    fig, (analog, digital) = plt.subplots(
        2, 1, sharex=True, figsize=(9, 5), height_ratios=(2, 1), layout="constrained"
    )
    analog.step(time, [
        int(row["raw_a"]) if row["sensor_a_ok"] == "1" else float("nan")
        for row in rows
    ], where="post", color="#146c94")
    analog.set_ylabel("Отсчёт АЦП")
    signals = [
        ("alarm_b", "Тревога B"),
        ("b_stuck", "Подозрение на залипание B"),
        ("sensor_a_ok", "Канал A исправен"),
    ]
    for level, (field, _) in enumerate(signals):
        series = diagnostics if field == "b_stuck" else rows
        digital.step(time, [level + 0.6 * int(row[field]) for row in series], where="post")
    digital.set(
        yticks=[level + 0.3 for level in range(len(signals))],
        yticklabels=[label for _, label in signals],
        xlabel="Время, с",
    )
    fig.savefig(ROOT / "two-sensors" / output, dpi=150)
    plt.close(fig)
    return alarm_share, pstdev(groups[False]), pstdev(groups[True])


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--wokwi", action="store_true", help="Построить графики по логам Wokwi")
    if parser.parse_args().wokwi:
        plot_thermostat(load("thermostat", "wokwi.csv"), "wokwi.png")
        rows = load("two-sensors", "wokwi.csv")
        share, _, _ = analyze_sensors(rows, rows, "wokwi.png")
        print(f"Тревога B в Wokwi {share:.1%}")
        raise SystemExit(0)

    raw_std, smooth_std, raw_range, smooth_range = plot_thermostat(load("thermostat"))
    print(f"Термостат. СКО {raw_std:.2f} и {smooth_std:.2f}, размах {raw_range} и {smooth_range:.2f}")
    share, normal, alarm = analyze_sensors(
        load("two-sensors"), load("two-sensors", "diagnostics.csv")
    )
    print(f"Тревога B {share:.1%}. СКО A без тревоги {normal:.2f}, при тревоге {alarm:.2f}")
