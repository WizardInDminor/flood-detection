import re
import sys
from statistics import mean, stdev
from pathlib import Path

import matplotlib.pyplot as plt

# Independently measured sensor-to-floor distance (cm).
REFERENCE_CM = 78.75 * 2.54


def analyze(filename):
    """Read one static test and calculate its statistics."""
    cycles = {}
    levels = {}
    pings = []

    with open(filename, encoding='utf-8', errors='replace') as file:
        for line in file:
            # Extract completed acquisition summaries.
            c = re.search(
                r'CYCLE id=(\d+) start_ms=(\d+) acquisition_us=(\d+) '
                r'attempted=(\d+) accepted=(\d+).*?median_cm=([\d.-]+|NA)', line)
            if c:
                cycles[int(c[1])] = (int(c[2]), int(c[3]), int(c[4]),
                                     int(c[5]), c[6])

            # Extract reported water levels.
            l = re.search(r'LEVEL cycle=(\d+).*?reported_cm=(-?\d+\.\d+)', line)
            if l:
                levels[int(l[1])] = float(l[2])

            # Extract complete, accepted individual ping records.
            p = re.search(r'PING cycle=(\d+) ping=\d+ trigger_us=\d+ '
                          r'gap_us=(?:\d+|NA) echo_us=\d+ cm=([\d.]+) result=ACCEPTED', line)
            if p:
                pings.append((int(p[1]), float(p[2])))

    # Include only cycles with both a summary and a level record.
    ids = [i for i in cycles if i in levels]
    valid = [i for i in ids if levels[i] >= 0 and cycles[i][4] != 'NA'
             and float(cycles[i][4]) >= 0 and cycles[i][3] > 0]
    distances = [float(cycles[i][4]) for i in valid]
    water = [levels[i] for i in valid]
    raw = [d for i, d in pings if i in valid]
    if min(len(distances), len(raw)) < 2:
        raise ValueError(f'Insufficient valid records in {filename}')

    # Use firmware counters for the acceptance rate.
    attempted = sum(cycles[i][2] for i in ids)
    accepted = sum(cycles[i][3] for i in ids)
    raw_sd, filtered_sd = stdev(raw), stdev(distances)
    error = mean(distances) - REFERENCE_CM
    print(f'\n{Path(filename).stem}')
    print(f'Completed cycles: {len(ids)}; valid cycles: {len(valid)}')
    print(f'Accepted pings: {accepted}/{attempted} ({100*accepted/attempted:.2f}%)')
    print(f'Complete accepted ping records used: {len(raw)}')
    print(f'Mean distance: {mean(distances):.4f} cm')
    print(f'Signed distance error: {error:+.4f} cm')
    print(f'Absolute distance error: {abs(error):.4f} cm ({100*abs(error)/REFERENCE_CM:.3f}%)')
    print(f'Mean water level: {mean(water):.4f} cm')
    print(f'Water level range: {min(water):.2f} to {max(water):.2f} cm')
    print(f'Peak-to-peak variation: {max(water)-min(water):.2f} cm')
    print(f'Raw / filtered distance SD: {raw_sd:.4f} / {filtered_sd:.4f} cm')
    print(f'SD reduction: {100*(1-filtered_sd/raw_sd):.1f}%' if raw_sd else 'SD reduction: undefined')
    print(f'Mean acquisition duration: {mean(cycles[i][1] for i in ids)/1000:.2f} ms')
    return raw_sd, filtered_sd


if len(sys.argv) < 2:
    sys.exit('Usage: python static_analysis.py file1.txt [file2.txt ...]')

files = sys.argv[1:]
results = [analyze(f) for f in files]
labels = [Path(f).stem.replace('_', ' ') for f in files]
x = range(len(files))
plt.figure(figsize=(8, 4.5))
plt.bar([i-0.18 for i in x], [r[0] for r in results], 0.36, label='Individual pings')
plt.bar([i+0.18 for i in x], [r[1] for r in results], 0.36, label='Median-filtered')
plt.xticks(list(x), labels)
plt.ylabel('Sample standard deviation (cm)')
plt.legend()
plt.grid(axis='y', alpha=0.3)
plt.tight_layout()
plt.savefig('median_filter_comparison.png', dpi=300)
plt.savefig('median_filter_comparison.pdf')
plt.show()
