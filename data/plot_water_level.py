import re
import sys
from pathlib import Path
import matplotlib.pyplot as plt


def read_water_levels(filename):
    """Extract timestamps and reported water levels."""

    timestamps = {}
    times = []
    levels = []

    with open(filename, "r", encoding="utf-8", errors="replace") as file:
        for line in file:

            # Extract cycle ID and acquisition timestamp.
            cycle = re.search(
                r"CYCLE id=(\d+) start_ms=(\d+)", line
            )

            if cycle:
                cycle_id = int(cycle.group(1))
                timestamps[cycle_id] = int(cycle.group(2)) / 1000

            # Extract the firmware's reported water level.
            level = re.search(
                r"LEVEL cycle=(\d+).*?reported_cm=(-?\d+\.\d+)", line
            )

            if level:
                cycle_id = int(level.group(1))
                water_level = float(level.group(2))

                if cycle_id in timestamps:
                    times.append(timestamps[cycle_id])
                    levels.append(
                        water_level if water_level >= 0 else float("nan")
                    )

    # Set the first retained measurement to time zero.
    if times:
        times = [t - times[0] for t in times]

    return times, levels


# Accept one or more filenames from the command line.
filenames = sys.argv[1:]

if not filenames:
    sys.exit("Usage: python plot_water_level.py file1.txt [file2.txt ...]")

plt.figure(figsize=(10, 5))

# Plot each experiment on the same axes.
for filename in filenames:
    times, levels = read_water_levels(filename)

    if not times:
        sys.exit(f"No measurement records found in {filename}")

    label = Path(filename).stem.replace("_", " ")
    plt.plot(times, levels, label=label)

# Add the firmware warning thresholds.
plt.axhline(7.62, color="darkgoldenrod", linestyle="--", label="Caution")
plt.axhline(15.24, color="darkorange", linestyle="--", label="Warning")
plt.axhline(30.48, color="red", linestyle="--", label="Danger")

plt.xlabel("Elapsed time from first retained sample (s)")
plt.ylabel("Water level (cm)")
plt.title("Flood Detection System - Water Level")
plt.ylim(0, 45)
plt.xlim(left=0)
plt.grid(alpha=0.3)
plt.legend(loc="best")
plt.tight_layout()

# Select the output filename.
if len(filenames) == 1:
    output = str(Path(filenames[0]).with_suffix(""))
else:
    output = "combined_water_levels"

# Save raster and vector versions.
plt.savefig(output + ".png", dpi=300)
plt.savefig(output + ".pdf")
plt.show()