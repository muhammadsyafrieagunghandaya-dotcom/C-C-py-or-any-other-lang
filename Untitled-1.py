"""
Thin-film Color Calculator
- Interactive Jupyter + fallback script
- Model: two-beam interference (I ∝ cos^2(Δ/2)), Δ = (4π n t)/λ + φ_ref
- Usage: run in Jupyter. If ipywidgets available you'll get sliders.
- If not, it will plot a default example (t=320 nm, n_layer=1.33, n_substrate=1.0).
"""

import numpy as np
import matplotlib.pyplot as plt

# Optional imports with graceful fallback
try:
    from scipy.signal import find_peaks
    has_scipy = True
except Exception:
    has_scipy = False

try:
    import ipywidgets as widgets
    from IPython.display import display, HTML
    has_widgets = True
except Exception:
    has_widgets = False

# ---------------------------------------------------------
# Utility: approximate wavelength (nm) -> sRGB color
# Simple piecewise approximation (good enough for visualization)
# Source idea: common approximations used for visualization
# ---------------------------------------------------------
def wavelength_to_rgb(wavelength, gamma=0.8):
    """Approximate mapping from wavelength (nm) in 380..780 to sRGB tuple 0..1."""
    wl = float(wavelength)
    if wl < 380:
        return (0.0, 0.0, 0.0)
    if wl <= 440:
        r = -(wl - 440) / (440 - 380)
        g = 0.0
        b = 1.0
    elif wl <= 490:
        r = 0.0
        g = (wl - 440) / (490 - 440)
        b = 1.0
    elif wl <= 510:
        r = 0.0
        g = 1.0
        b = -(wl - 510) / (510 - 490)
    elif wl <= 580:
        r = (wl - 510) / (580 - 510)
        g = 1.0
        b = 0.0
    elif wl <= 645:
        r = 1.0
        g = -(wl - 645) / (645 - 580)
        b = 0.0
    elif wl <= 780:
        r = 1.0
        g = 0.0
        b = 0.0
    else:
        return (0.0, 0.0, 0.0)

    # intensity correction near vision limits
    if wl <= 420:
        factor = 0.3 + 0.7*(wl - 380)/(420 - 380)
    elif wl <= 700:
        factor = 1.0
    else:
        factor = 0.3 + 0.7*(780 - wl)/(780 - 700)

    def adjust(c):
        if c == 0.0:
            return 0.0
        return (factor * (c ** gamma))

    return (adjust(r), adjust(g), adjust(b))

# ---------------------------------------------------------
# Physics model functions
# ---------------------------------------------------------
n_air = 1.0
wl = np.linspace(400.0, 700.0, 3000)  # vacuum wavelengths in nm

def reflection_phase_shift(n1, n2):
    """
    Phase shift on reflection for non-absorbing media:
    - shift = pi when reflecting from lower -> higher index (phase inversion)
    - shift = 0 when reflecting from higher -> lower
    (This is the common idealized rule for dielectric interfaces.)
    """
    return np.pi if n2 > n1 else 0.0

def intensity_two_beam(n_layer, t_nm, n_substrate, wavelengths_nm):
    """
    Two-beam interference approximation:
    - propagation phase between the two reflected beams: 2 * k * n_layer * t -> used as 4π n t / λ (since λ vacuum)
    - total Δ = propagation_phase + (phi_top - phi_bottom)
    - I ∝ cos^2(Δ/2)
    Returns: normalized intensity array (0..1) and Delta (radians)
    """
    t = float(t_nm)
    phi_top = reflection_phase_shift(n_air, n_layer)
    phi_bottom = reflection_phase_shift(n_layer, n_substrate)
    phi_ref = phi_top - phi_bottom  # net reflection phase difference
    prop_phase = 4.0 * np.pi * n_layer * t / wavelengths_nm  # radians
    Delta = prop_phase + phi_ref
    I = np.cos(Delta / 2.0) ** 2
    # normalize to 0..1 (already in that range theoretically)
    return I, Delta

def find_spectral_peaks(wavelengths, intensity, num_peaks=5):
    """Find local maxima. Use scipy if available, else simple neighbor check."""
    if has_scipy:
        peaks, props = find_peaks(intensity, height=0)
        if len(peaks) == 0:
            return np.array([]), np.array([])
        # sort by intensity height descending
        inds = peaks[np.argsort(props['peak_heights'])][::-1]
        selected = inds[:num_peaks]
        return wavelengths[selected], intensity[selected]
    else:
        # naive local maxima
        idxs = np.where((intensity[1:-1] > intensity[:-2]) & (intensity[1:-1] > intensity[2:]))[0] + 1
        if len(idxs) == 0:
            return np.array([]), np.array([])
        idxs_sorted = idxs[np.argsort(intensity[idxs])][::-1]
        selected = idxs_sorted[:num_peaks]
        return wavelengths[selected], intensity[selected]

# ---------------------------------------------------------
# Plotting and UI
# ---------------------------------------------------------
def plot_spectrum(n_layer=1.33, t_nm=320, n_substrate=1.0, show_color_patch=True):
    I, Delta = intensity_two_beam(n_layer, t_nm, n_substrate, wl)
    peaks_wl, peaks_I = find_spectral_peaks(wl, I, num_peaks=5)

    fig, ax = plt.subplots(figsize=(9,5))
    ax.plot(wl, I, linewidth=2)
    ax.set_xlim(400,700)
    ax.set_ylim(-0.02,1.02)
    ax.set_xlabel("Wavelength (nm)")
    ax.set_ylabel("Relative reflected intensity (arb. units)")
    ax.set_title(f"Thin-film reflected spectrum — t={t_nm:.0f} nm, n_layer={n_layer:.3f}, n_sub={n_substrate:.3f}")

    # mark maxima
    if len(peaks_wl) > 0:
        for pw, pI in zip(peaks_wl, peaks_I):
            ax.axvline(pw, linestyle='--', linewidth=0.8)
            ax.plot(pw, pI, 'o')
            ax.text(pw+3, max(0,pI-0.08), f"{pw:.1f} nm", rotation=90, va='top', fontsize=9)

    # show approximate 'dominant color' patch corresponding to strongest peak
    if show_color_patch and len(peaks_wl) > 0:
        main_wl = peaks_wl[np.argmax(peaks_I)]
        rgb = wavelength_to_rgb(main_wl)
        # position a small rectangle as color patch
        ax_color = fig.add_axes([0.78, 0.72, 0.12, 0.18])  # axes for color swatch
        ax_color.axis('off')
        ax_color.add_patch(plt.Rectangle((0,0),1,1, color=rgb))
        ax.text(0.78, 0.7, f"Dominant\n{main_wl:.1f} nm", transform=fig.transFigure, fontsize=9)

    plt.tight_layout()
    plt.show()
    return peaks_wl, peaks_I

# ---------------------------------------------------------
# Interactive interface (if available)
# ---------------------------------------------------------
def start_interactive():
    if not has_widgets:
        print("ipywidgets not available. Showing static example for t=320 nm, n=1.33, n_sub=1.0\n"
              "To enable interactivity, install ipywidgets (pip install ipywidgets) and run in Jupyter.")
        peaks_wl, peaks_I = plot_spectrum(1.33, 320, 1.0)
        if len(peaks_wl) > 0:
            print("Detected peaks (nm):", ", ".join([f"{w:.1f}" for w in peaks_wl]))
        return

    t_slider = widgets.IntSlider(value=320, min=10, max=1000, step=1, description='t (nm)', continuous_update=False)
    n_layer_slider = widgets.FloatSlider(value=1.33, min=1.2, max=2.0, step=0.01, description='n_layer', continuous_update=False)
    n_sub_slider = widgets.FloatSlider(value=1.0, min=1.0, max=2.5, step=0.01, description='n_substrate', continuous_update=False)
    ui = widgets.HBox([t_slider, n_layer_slider, n_sub_slider])

    out = widgets.interactive_output(plot_spectrum, {'n_layer': n_layer_slider, 't_nm': t_slider, 'n_substrate': n_sub_slider})
    display(HTML("<h3>Thin-Film Color Calculator (interactive)</h3>"))
    display(ui, out)
    print("Tip: slide t and n_layer to see puncak bergeser. Nilai-nilai mengikuti syarat 2 n t = (m+1/2) λ.")

# ---------------------------------------------------------
# If script executed directly, start interactive or show example
# ---------------------------------------------------------
if __name__ == "__main__":
    # If in Jupyter (widget env) prefer interactive, else show example plot and print peaks
    try:
        # detect Jupyter by presence of get_ipython
        get_ip = globals().get('get_ipython', None)
        in_jupyter = (get_ip is not None and callable(get_ip))
    except Exception:
        in_jupyter = False

    if in_jupyter and has_widgets:
        start_interactive()
    else:
        # static demo
        print("Demonstration: t=320 nm, n_layer=1.33, n_substrate=1.0")
        peaks_wl, peaks_I = plot_spectrum(1.33, 320, 1.0)
        if len(peaks_wl) > 0:
            print("Detected peaks (nm):", ", ".join([f"{w:.1f}" for w in peaks_wl]))
        print("\nIf you want interactivity, run this file in Jupyter and install ipywidgets:")
        print("  pip install ipywidgets")
