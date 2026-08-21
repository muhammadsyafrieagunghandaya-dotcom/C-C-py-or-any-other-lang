# ============================================================
# Simulasi Efek Doppler 2D
# Frekuensi Teramati f' vs Posisi Sumber xs
# ============================================================

import numpy as np
import matplotlib.pyplot as plt

# ------------------- Parameter Fisik ------------------------
f = 500              # Frekuensi sumber (Hz)
v = 340              # Kecepatan suara (m/s)
vs = 30              # Kecepatan sumber (m/s)

# Posisi pengamat
xo, yo = 0, 50

# Lintasan sumber (bergerak sepanjang sumbu-x)
xs = np.linspace(-300, 300, 2000)
ys = 0  # sumber bergerak di y = 0

# ------------------- Perhitungan Vector ---------------------
# Vektor dari sumber ke pengamat
dx = xo - xs
dy = yo - ys

# Jarak sumber ke pengamat
r = np.sqrt(dx**2 + dy**2)

# Unit vector r-hat dari sumber menuju pengamat
ux = dx / r
uy = dy / r

# Vektor kecepatan sumber (bergerak ke kanan sepanjang +x)
vsx = vs
vsy = 0

# Komponen kecepatan radial (proyeksi v_s ke r-hat)
vradial = vsx * ux + vsy * uy      # positif = mendekat, negatif = menjauh

# ------------------- Rumus Doppler --------------------------
f_prime = f * v / (v - vradial)

# ------------------- Plot Hasil -----------------------------
plt.figure(figsize=(9, 5))
plt.plot(xs, f_prime, linewidth=2)

plt.title("Frekuensi Doppler Teramati vs Posisi Sumber", fontsize=15)
plt.xlabel("Posisi Sumber xs (m)", fontsize=12)
plt.ylabel("Frekuensi Teramati f′ (Hz)", fontsize=12)

plt.grid(True, linestyle="--", alpha=0.5)
plt.tight_layout()
plt.show()
