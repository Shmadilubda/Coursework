# Optional independent verification; the C++ program needs no Python.
import csv
from pathlib import Path
root = Path(__file__).resolve().parents[1]
summary = list(csv.DictReader((root/'results/summary.csv').open()))
hourly = list(csv.DictReader((root/'results/hourly.csv').open()))
assert len(summary) == 9
assert len(hourly) == 9*169
for row in summary:
    limit, n = int(row['threshold']), int(row['people'])
    observed = [int(x['co2']) for x in hourly if int(x['threshold']) == limit and int(x['people']) == n]
    expected = [500]
    on = 0
    for day in range(7):
        for hour in range(24):
            active = expected[-1] >= limit
            on += active
            delta = (60*n if 8 <= hour < 20 else 0) - (400 if active else 25)
            expected.append(max(450, expected[-1]+delta))
    assert observed == expected
    assert int(row['over1000']) == sum(x > 1000 for x in expected[1:])
    assert int(row['max_co2']) == max(expected)
    assert int(row['on_hours']) == on
    assert float(row['energy_kwh']) == on * .25
    if (limit, n) == (800, 3):
        assert observed[8:13] == [450, 605, 760, 915, 695]
    if (limit, n) == (800, 1):
        assert int(row['over1000']) == 0
print("PASS: 9 summary rows, 1521 CO2 values, manual example and all indicators.")
