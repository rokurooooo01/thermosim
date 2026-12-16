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
 
# Build & Run

`ThermoSim.cpp` uses only standard C++ headers (`<iostream>`, `<iomanip>`, `<cmath>`, `<string>`) with zero external library dependencies.

```bash
g++ -std=c++17 -O2 -Wall ThermoSim.cpp -o thermosim
./thermosim
```

On Windows (MinGW / MSVC):

```powershell
g++ -std=c++17 -O2 ThermoSim.cpp -o thermosim.exe
.\thermosim.exe
```

# Sample Output (Mode 1 — $\text{CO}_2$ Isothermal Compression Sweep)

```text
==========================================================================================
  ISOTHERMAL COMPRESSION SWEEP: Carbon Dioxide (CO2) | n = 2.00 mol | T = 290.00 K
  Critical Point: Tc = 303.78 K, Pc = 7394.04 kPa | Boyle Temp: Tb = 1025.27 K
==========================================================================================
  [WARNING] Operating temperature (290.00 K) is below Tc (303.78 K).
            Gas may liquefy under high compression; single-phase model limited.
------------------------------------------------------------------------------------------
Vol(L)     P_Id(kPa) P_Id(atm) P_vdW(kPa) P_vdW(atm)      Z  Dev(%)  Plot [I=Ideal, R=Real]
------------------------------------------------------------------------------------------
5.00          964.48      9.52     923.00       9.11  0.957    4.30%  |   =                |
4.20         1148.19     11.33    1089.48      10.75  0.949    5.11%  |   RI               |
3.40         1418.35     14.00    1328.94      13.12  0.937    6.30%  |    RI              |
2.60         1854.76     18.31    1702.37      16.80  0.918    8.22%  |      RI            |
1.80         2679.10     26.44    2363.16      23.32  0.882   11.79%  |        R I         |
1.00         4822.39     47.59    3816.67      37.67  0.791   20.86%  |              R    I|
------------------------------------------------------------------------------------------
  RMS Pressure Difference : 437.35 kPa (4.32 atm) | Peak Deviation: 20.86 %
  Isothermal Work (Ideal) : -7761.33 J
  Isothermal Work (Real)  : -6943.95 J
  Gas Behavior Class      : Attraction-Dominated (T < Tb, Z < 1; real pressure lower than ideal)
==========================================================================================
```

Repository Structure

```text
├── ThermoSim.cpp                           # Complete C++ console implementation (646 lines)
├── THERMOSIM_CSC415_Final_Report-v3.docx   # Full CSC 415 technical report, PAC/IPO, & ISO 5807 flowcharts
└── README.md
```
  * Renders proportional ASCII deviation bars (`0–50%` scale) and identifies the species exhibiting peak departure from ideality.
* **Physical Boundary Enforcement:**
  * Validates positive thermodynamic inputs and enforces the molecular covolume limit ($V > n \cdot b$) to prevent unphysical negative free-volume states and division-by-zero singularities.
