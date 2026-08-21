import numpy as np
import matplotlib.pyplot as plt
import matplotlib.animation as animation

# Parameter awal
E0y = 1.0  # Amplitudo gelombang datang (polarisasi vertikal)
theta = np.linspace(0, np.pi, 180)  # Sudut polarisator (0 hingga 180 derajat)

# Fungsi untuk menghitung amplitudo medan listrik yang ditransmisikan
def E_transmitted(theta):
    return E0y * np.cos(theta)

# Fungsi untuk menghitung intensitas
def intensity(theta):
    return (E0y * np.cos(theta))**2

# Setup figure dan axes
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 6))
ax1.set_xlim(-1.5, 1.5)
ax1.set_ylim(-1.5, 1.5)
ax1.set_xlabel("X")
ax1.set_ylabel("Y")
ax1.set_title("Animasi Hukum Malus")

ax2.set_xlim(0, 180)
ax2.set_ylim(0, 1)
ax2.set_xlabel("Sudut (derajat)")
ax2.set_ylabel("Intensitas")
ax2.set_title("Intensitas vs Sudut Polarisator")

# Garis statis untuk sumbu transmisi polarisator
line, = ax1.plot([], [], lw=2)
# Vektor medan listrik yang ditransmisikan
vector, = ax1.plot([], [], lw=2, color='red')
# Plot intensitas
intensity_plot, = ax2.plot([], [], lw=2, color='blue')

# Fungsi inisialisasi animasi
def init():
    line.set_data([], [])
    vector.set_data([], [])
    intensity_plot.set_data([], [])
    return line, vector, intensity_plot

# Fungsi animasi
def animate(i):
    # Sudut saat ini
    angle = theta[i]

    # Hitung koordinat garis polarisator
    x = [0, np.cos(angle)]
    y = [0, np.sin(angle)]
    line.set_data(x, y)

    # Hitung amplitudo medan listrik yang ditransmisikan
    Etrans = E_transmitted(angle)

    # Hitung koordinat vektor medan listrik
    vx = [0, Etrans * np.cos(angle)]
    vy = [0, Etrans * np.sin(angle)]
    vector.set_data(vx, vy)

    # Plot intensitas
    angle_degrees = np.degrees(theta[:i+1])
    intensities = intensity(theta[:i+1])
    intensity_plot.set_data(angle_degrees, intensities)

    return line, vector, intensity_plot

# Membuat animasi
ani = animation.FuncAnimation(fig, animate, init_func=init, frames=len(theta), interval=20, blit=True)

# Menyimpan animasi sebagai GIF (membutuhkan ImageMagick)
ani.save('hukum_malus.gif', writer='imagemagick', fps=30)

# Menampilkan animasi (opsional)
plt.show()