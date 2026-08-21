import cmath
import math

def solve_single_stub(ZL, Z0):
    zL_norm = ZL / Z0
    yL = 1 / zL_norm
    g, b = yL.real, yL.imag
    
    # Mencari d agar Re(yin) = 1
    # Persamaan: g = (1 + Gamma^2 - 2*Gamma*cos(theta))/(1 + Gamma^2 + 2*Gamma*cos(theta))
    # Dengan pendekatan analitis:
    Gamma = (zL_norm - 1) / (zL_norm + 1)
    mag_gamma = abs(Gamma)
    phi = cmath.phase(Gamma)
    
    # Jarak d untuk g=1: cos(2*beta*d + phi) = mag_gamma
    d = (math.acos(mag_gamma) - phi) / (2 * 2 * math.pi)
    if d < 0: d += 0.5
    
    # Admitansi di titik d: yin = 1 + j*b_in
    b_in = (2 * mag_gamma * math.sin(2 * 2 * math.pi * d + phi)) / \
           (1 - mag_gamma**2) # Sederhana
    
    # Panjang stub hubung singkat untuk membatalkan b_in
    # l = (1/(2*pi)) * arctan(-1/b_in)
    l = (math.atan(-1/b_in) / (2 * math.pi))
    if l < 0: l += 0.5
    
    return d, l

d, l = solve_single_stub(50 + 50j, 50)
print(f"Hasil Komputasi: d = {d:.4f} lambda, l = {l:.4f} lambda")