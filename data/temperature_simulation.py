import matplotlib.pyplot as plt

# Proposed field installation parameters.
MOUNT_HEIGHT_CM = 350.0
NOMINAL_SOUND_SPEED = 343.0

# Final warning thresholds (cm).
thresholds = {
    "Caution (7.62 cm)": 7.62,
    "Warning (15.24 cm)": 15.24,
    "Danger (30.48 cm)": 30.48
}

# Temperature range from 0 to 40 degrees Celsius.
temperatures = range(41)

plt.figure(figsize=(10, 5))

for label, level in thresholds.items():

    # Actual distance from the sensor to the water.
    distance = MOUNT_HEIGHT_CM - level

    errors = []

    for temperature in temperatures:

        # Temperature-dependent speed of sound (m/s).
        sound_speed = 331.3 + 0.606 * temperature

        # Signed water-level indication error (cm).
        error = distance * (
            1 - NOMINAL_SOUND_SPEED / sound_speed
        )

        errors.append(error)

    plt.plot(temperatures, errors, label=label)

# Zero-error reference.
plt.axhline(0, color="black", linestyle="--", linewidth=1)

plt.xlabel("Air temperature (°C)")
plt.ylabel("Water-level indication error (cm)")
plt.title("Temperature-Dependent Error at 350 cm Mounting Height")
plt.grid(alpha=0.3)
plt.legend()
plt.tight_layout()

plt.savefig("simulation.png", dpi=300)
plt.savefig("simulation.pdf")
plt.show()