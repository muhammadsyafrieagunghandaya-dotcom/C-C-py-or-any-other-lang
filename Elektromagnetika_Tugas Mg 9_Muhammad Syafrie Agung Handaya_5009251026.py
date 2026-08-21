import numpy as np
import matplotlib.pyplot as plt

# Konstanta Fisika
epsilon_0 = 8.854e-12  # Permitivitas ruang hampa (F/m)
mu_0 = 1.256e-6        # Permeabilitas ruang hampa (H/m)

def calculate_propagation_params(f, epsilon_r, sigma):
    omega = 2 * np.pi * f
    epsilon = epsilon_r * epsilon_0
    
    # Menghitung Alpha (konstanta redaman) dan Beta (konstanta fase)
    # Rumus umum untuk medium lossy
    term1 = omega * np.sqrt((mu_0 * epsilon) / 2)
    term2 = np.sqrt(1 + (sigma / (omega * epsilon))**2)
    
    alpha = term1 * np.sqrt(term2 - 1)
    beta = term1 * np.sqrt(term2 + 1)
    
    return alpha, beta

# Parameter Input
f = 1e9          # 1 GHz
E0 = 100         # V/m
z = np.linspace(0, 5, 1000)  # Jarak 0 sampai 5 meter

# (a) Air Tawar
alpha_tawar, beta_tawar = calculate_propagation_params(f, 80, 5e-3)
Ex_tawar = E0 * np.exp(-alpha_tawar * z) * np.cos(-beta_tawar * z)
envelope_tawar = E0 * np.exp(-alpha_tawar * z)

# (b) Air Laut
alpha_laut, beta_laut = calculate_propagation_params(f, 80, 4)
Ex_laut = E0 * np.exp(-alpha_laut * z) * np.cos(-beta_laut * z)
envelope_laut = E0 * np.exp(-alpha_laut * z)

# Visualisasi
plt.figure(figsize=(12, 8))

# Subplot 1: Air Tawar
plt.subplot(2, 1, 1)
plt.plot(z, Ex_tawar, label=f'Medan $E_x(z)$ (Lossy)', color='blue')
plt.plot(z, envelope_tawar, '--', color='red', alpha=0.6, label='Envelope $+E_0 e^{-\\alpha z}$')
plt.plot(z, -envelope_tawar, '--', color='red', alpha=0.6)
plt.title(f'Redaman Gelombang di Air Tawar (f=1GHz, $\\sigma$=5e-3 S/m)')
plt.ylabel('Amplitudo (V/m)')
plt.grid(True)
plt.legend()

# Subplot 2: Air Laut
plt.subplot(2, 1, 2)
plt.plot(z, Ex_laut, label=f'Medan $E_x(z)$ (Good Conductor)', color='green')
plt.plot(z, envelope_laut, '--', color='red', alpha=0.6, label='Envelope')
plt.plot(z, -envelope_laut, '--', color='red', alpha=0.6)
plt.title(f'Redaman Gelombang di Air Laut (f=1GHz, $\\sigma$=4 S/m)')
plt.xlabel('Jarak z (meter)')
plt.ylabel('Amplitudo (V/m)')
plt.grid(True)
plt.legend()

plt.tight_layout()
plt.show()

# Output Nilai Penetration Depth
print(f"Skin Depth (δ) Air Tawar: {1/alpha_tawar:.4f} meter")
print(f"Skin Depth (δ) Air Laut: {1/alpha_laut:.4f} meter")