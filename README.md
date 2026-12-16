# THERMOSIM
A group project for CSC 415 Fundamentals in Computer Problem Solving

# Overview of the repository
This is a repository containing all materials created for group project assessment for CSC 415 Fundamentals in Computer Problem Solving. The creation of this program were done by

1. Asfa Izzat (rokurooooo01) - Group Director
2. Syahmi Azimat
3. Tun Ahmad Syakirin Aimi
4. f

for Mr. Wan Muhammad Ikhwan Bin Wan Mohammad, our CSC 415 lecturer.

# Contents available in the repository
In this repository, visitors are expected to find these files:

1. README.txt
2. pseudocode.txt
3. thermosim.cpp

For the purpose of submission, addition of thermosim_report.docx, thermosim_flowchart.docx and a different README.txt were created and all are compiled together in a .zip file.

# What is THERMOSIM?
Thermosim is a modular C++ console application that compares **Ideal Gas Law** predictions against the **Van der Waals cubic equation of state** across multi-stage isothermal volume compressions and fixed-container multi-gas benchmarks.

# Core Capabilities
* **Mode 1 — Isothermal Volume Compression Sweep (Single Gas):**
  * Compresses a selected gas species (4 built-in presets or custom Van der Waals constants $a, b$) across **6 evenly spaced volume steps** from $V_i$ to $V_f$ at constant temperature $T$.
  * Computes dual-unit pressures ($\text{kPa}$ and $\text{atm}$), compressibility factor ($Z$), relative percentage deviation, Root-Mean-Square (RMS) pressure discrepancy, and analytical isothermal compression work ($W_{\text{ideal}}$ vs. $W_{\text{vdW}}$).
  * Classifies molecular force regimes using the **Boyle Temperature** ($T < T_b$ attraction-dominated vs. $T \ge T_b$ repulsion-dominated), issues **Critical Point liquefaction alerts** ($T < T_c$), and renders a dual-marker ASCII pressure plot (`I` vs. `R`).
* **Mode 2 — Multi-Gas Non-Ideality Benchmark (Fixed Container):**
  * Evaluates $\text{N}_2$, $\text{CO}_2$, $\text{H}_2\text{O}$, and $\text{He}$ simultaneously under identical $(n, T, V_{\text{fixed}})$ vessel conditions against the Ideal Gas reference pressure.
  * Renders proportional ASCII deviation bars (`0–50%` scale) and identifies the species exhibiting peak departure from ideality.
* **Physical Boundary Enforcement:**
  * Validates positive thermodynamic inputs and enforces the molecular covolume limit ($V > n \cdot b$) to prevent unphysical negative free-volume states and division-by-zero singularities.
