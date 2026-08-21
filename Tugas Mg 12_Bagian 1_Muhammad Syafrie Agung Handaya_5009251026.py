import skrf as rf
import matplotlib.pyplot as plt
from skrf.plotting import smith

# Parameter soal A1
z0 = 50
zl_ohm = 25 + 50j
zl_norm = zl_ohm / z0

# Membuat plot Smith Chart
plt.figure(figsize=(8,8))
smith_plot = smith.SmithChart()

# Plot titik beban
plt.plot(zl_norm.real, zl_norm.imag, 'ro', label=f'ZL norm: {zl_norm}')

# Plot lingkaran SWR (VSWR circle)
vswr = (1 + abs((zl_norm - 1)/(zl_norm + 1))) / (1 - abs((zl_norm - 1)/(zl_norm + 1)))
circle = plt.Circle((0, 0), (vswr-1)/(vswr+1), color='blue', fill=False, linestyle='--', label=f'VSWR = {vswr:.2f}')
plt.gca().add_artist(circle)

plt.legend()
plt.title("Bagan Smith Komputasional: Beban ZL = 25+j50 Ohm")
plt.show()