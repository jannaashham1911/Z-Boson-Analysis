import matplotlib.pyplot as plt
import numpy as np

print("Reading the C++ results...")
# 1. Read the file 
masses = np.loadtxt("mass_results.txt")

print(f"Plotting {len(masses)} decay events...")

# 2. Create the Histogram
plt.figure(figsize=(10, 6))
plt.hist(masses, bins=100, range=(60, 120), color='#1f77b4', alpha=0.7, edgecolor='black', linewidth=0.5, label='Data')

plt.title("Invariant Mass Reconstruction: Z $\\rightarrow \\mu^+ \\mu^-$", fontsize=15)
plt.xlabel("Invariant Mass [GeV]", fontsize=12)
plt.ylabel("Number of Events", fontsize=12)
plt.grid(True, linestyle='--', alpha=0.5)
plt.legend()

# 4. Save the image
plt.savefig("z_boson_peak.png")
print(" Open 'z_boson_peak.png' ")