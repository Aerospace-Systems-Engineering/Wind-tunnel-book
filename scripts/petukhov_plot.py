"""
petukhov_plot.py
================
Plot the Petukhov friction-factor correlation and its power-law approximation
optimised over the PROTOFLOW application range.

Application range: 1e4 <= Re <= 1e6 (suitable for all wind-tunnel components).
Power-law reference: geometric mean of [1e4, 1e6] = 1e5 (round, intuitive).

Run from the repo root: python scripts/petukhov_plot.py
Output: static/img/petukhov_friction.png  (and .pdf)
"""

import numpy as np
import matplotlib.pyplot as plt
import matplotlib.ticker as ticker
from pathlib import Path

# ---------------------------------------------------------------------------
# Air properties — ISA sea level
# ---------------------------------------------------------------------------
rho = 1.225       # kg/m³
mu  = 1.789e-5    # Pa·s

# ---------------------------------------------------------------------------
# Application range
# ---------------------------------------------------------------------------
Re_min = 1e4
Re_max = 1e6

# ---------------------------------------------------------------------------
# Petukhov correlation
# ---------------------------------------------------------------------------
def petukhov(Re):
    return (1.82 * np.log10(Re) - 1.64) ** -2

# ---------------------------------------------------------------------------
# Best-fit power law over application range (least squares in log-log space)
# Reference: geometric mean of [Re_min, Re_max] = 1e5
# ---------------------------------------------------------------------------
Re_ref = np.sqrt(Re_min * Re_max)   # = 1e5 exactly

log_Re = np.linspace(np.log(Re_min), np.log(Re_max), 2000)
Re_s   = np.exp(log_Re)
coeffs = np.polyfit(log_Re, np.log(petukhov(Re_s)), 1)
n      = -coeffs[0]                 # power-law exponent
f_ref  = petukhov(Re_ref)          # exact Petukhov at reference Re

# ---------------------------------------------------------------------------
# Plot range: 10^3 – 10^7
# ---------------------------------------------------------------------------
Re_plot = np.logspace(3, 7, 800)
f_pet   = petukhov(Re_plot)
f_power = f_ref * (Re_plot / Re_ref) ** (-n)

# ---------------------------------------------------------------------------
# Plot
# ---------------------------------------------------------------------------
fig, ax = plt.subplots(figsize=(8, 4.8))

blue = '#2563EB'
red  = '#DC2626'

ax.semilogx(Re_plot, f_pet,   color=blue, lw=2.0,
            label='Petukhov correlation')
ax.semilogx(Re_plot, f_power, color=red,  lw=1.5, ls='--',
            label=fr'Power law  $f \propto Re^{{-{n:.3f}}}$')

# Operating range shading
ax.axvspan(Re_min, Re_max, alpha=0.08, color=blue,
           label=r'Application range  ($10^4 \leq Re \leq 10^6$)')

# Reference point marker (geometric mean = 1e5)
ax.plot(Re_ref, f_ref, 's', color=red, ms=7, zorder=6,
        label=fr'Reference  $Re_\mathrm{{ref}} = 10^5$,  $f_\mathrm{{ref}} = {f_ref:.4f}$')
ax.axvline(Re_ref, color='grey', lw=0.8, ls=':', zorder=1)

# Axis formatting
ax.set_xlabel(r'Reynolds number  $Re$  [–]', fontsize=11)
ax.set_ylabel(r'Darcy friction factor  $f$  [–]', fontsize=11)
ax.set_title('Petukhov correlation', fontsize=11)
ax.set_xlim(3e3, 5e6)
ax.set_ylim(0,0.06)

ax.yaxis.set_major_formatter(ticker.FormatStrFormatter('%.3f'))
ax.yaxis.set_minor_locator(ticker.AutoMinorLocator())
ax.grid(which='major', lw=0.5, alpha=0.4)
ax.grid(which='minor', lw=0.3, alpha=0.2)
ax.legend(fontsize=9, framealpha=0.9)

plt.tight_layout()

out_dir = Path(__file__).parent.parent / 'static' / 'img'
out_dir.mkdir(parents=True, exist_ok=True)
plt.savefig(out_dir / 'petukhov_friction.png', dpi=150, bbox_inches='tight')
plt.savefig(out_dir / 'petukhov_friction.pdf', bbox_inches='tight')
print(f"Saved to {out_dir}/petukhov_friction.{{png,pdf}}")

# ---------------------------------------------------------------------------
# Summary
# ---------------------------------------------------------------------------
print(f"\nApplication range: Re = {Re_min:.1e} – {Re_max:.1e}")
print(f"Reference (geometric mean): Re_ref = {Re_ref:.1e},  f_ref = {f_ref:.5f}")
print(f"Power-law exponent: n = {n:.4f}")
print(f"\nApproximation errors over application range:")
for Re_c in [1e4, 3e4, 1e5, 3e5, 6.85e5, 1e6]:
    f_ex = petukhov(Re_c)
    f_pw = f_ref * (Re_c / Re_ref)**(-n)
    err  = (f_pw - f_ex)/f_ex * 100
    print(f"  Re={Re_c:.2e}  f_exact={f_ex:.5f}  f_power={f_pw:.5f}  err={err:+.2f}%")
