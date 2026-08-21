import numpy as np
import matplotlib.pyplot as plt

 # --- 1. Parameter ---
lmbda = 500e-9 # Panjang gelombang (500 nm)
L = 1.0 # Jarak ke layar (1 m)
 d = 0.2e-3 # Jarak antar celah (0.2 mm)
 a = 0.04e-3 # Lebar setiap celah (0.04 mm)

 # --- 2. Pengaturan Sumbu ---
 y = np.linspace(-0.02, 0.02, 2000) # Layar selebar 4 cm
 sin_theta = y / L

 # --- 3. Hitung Suku Interferensi dan Difraksi ---
 # Suku Interferensi ( cepat )
 delta_phi = (2 * np.pi / lmbda) * d * sin_theta
 interference_term = (np.cos(delta_phi / 2))**2

 # Suku Difraksi ( selubung lambat )
 beta = (2 * np.pi / lmbda) * a * sin_theta
 # Hindari pembagian dengan nol di pusat
 beta[beta == 0] = 1e-10
 diffraction_term = (np.sin(beta / 2) / (beta / 2))**2

 # --- 4. Pola Total ---
 intensity_total = interference_term * diffraction_term

 # --- 5. Visualisasi Hasil ---
 plt.figure(figsize=(12, 7))