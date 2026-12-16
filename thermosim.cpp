// ============================================================================
// PROJECT TITLE : THERMOSIM - Real vs. Ideal Gas Thermodynamics Analyzer
// COURSE        : CSC415 - Mini Group Project
// DESCRIPTION   : Compares Ideal Gas Law predictions against the Van der Waals
//                 Real Gas model across isothermal volume compressions (Mode 1)
//                 and multi-gas fixed-container benchmarks (Mode 2).
// ============================================================================

#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>

using namespace std;

// Global thermodynamic constants
const double R_GAS = 8.31446;       // Universal gas constant in J/(mol*K)
const double KPA_PER_ATM = 101.325; // Conversion factor: 1 atm = 101.325 kPa
const int NUM_GASES = 4;            // Number of built-in preset gas species
const int SWEEP_STEPS = 6;          // Number of volume points in Mode 1

// ============================================================================
// FUNCTION PROTOTYPES
// ============================================================================

// Display & Menu Helpers 
void displayMainBanner();
void displayGasSelectionTable(const string gasNames[], const double vdwA[],
                              const double vdwB[], int numGases);

// Call-by-Value Physics & Visual Functions
double kpaToAtm(double pKpa);
double calcIdealPressure(double n, double T, double vLiters);
double calcVdwPressure(double n, double T, double vLiters, double a, double b);
double calcCompressibilityZ(double pVdwKpa, double vLiters, double n, double T);
double calcCriticalTemp(double a, double b);
double calcCriticalPressureKpa(double a, double b);
double calcBoyleTemp(double a, double b);
double calcIdealWork(double n, double T, double vStartL, double vEndL);
double calcVdwWork(double n, double T, double vStartL, double vEndL, double a, double b);
void drawDualPressurePlot(double pIdeal, double pVdw, double maxScale, int width);
void drawDeviationBar(double percentage, int maxWidth, char symbol);

// Sub-Process & Call-by-Reference Functions 
void runMode1_CompressionSweep(const string gasNames[], const double vdwA[],
                               const double vdwB[], int numGases);

void computeCompressionSweep(double n, double T, double vStartL, double vEndL,
                             double a, double b, double sweepData[][7], int steps,
                             double &rmsErrorKpa, double &maxDevPct, double &maxScaleKpa);

void displayMode1Report(string gasName, double n, double T, double vStartL,
                        double vEndL, double a, double b,
                        const double sweepData[][7], int steps,
                        double rmsErrorKpa, double maxDevPct, double maxScaleKpa);

void runMode2_MultiGasBenchmark(const string gasNames[], const double vdwA[],
                                const double vdwB[], int numGases);

void evaluateMultiGasTable(double n, double T, double vFixedL,
                           const string gasNames[], const double vdwA[],
                           const double vdwB[], int numGases,
                           string &mostNonIdealGas, double &highestDeviation);

// ============================================================================
// MAIN FUNCTION ([Chart 1] Main Program Controller)
// ============================================================================
int main()
{
    // [Chart 1] Initialize gas data (1D parallel arrays) and gas constant
    string gasNames[NUM_GASES] = {
        "Nitrogen (N2)",
        "Carbon Dioxide (CO2)",
        "Water Vapor (H2O)",
        "Helium (He)"
    };
    double vdwA[NUM_GASES] = {0.1370, 0.3640, 0.5536, 0.00346};
    double vdwB[NUM_GASES] = {0.0000387, 0.0000427, 0.0000305, 0.0000238};

    int choice = 0;

    // [Chart 1] Main menu loop (do..while)
    do
    {
        displayMainBanner();
        cout << "  [1] Mode 1: Isothermal Volume Compression Sweep (Single Gas)\n";
        cout << "  [2] Mode 2: Multi-Gas Non-Ideality Benchmark (Fixed Container)\n";
        cout << "  [3] Exit Program\n";
        cout << setfill('=') << setw(90) << "=" << setfill(' ') << "\n";
        cout << "Enter choice (1-3): ";
        cin >> choice;

        // [Chart 1] Route choice using if-else control structure
        if (choice == 1)
        {
            runMode1_CompressionSweep(gasNames, vdwA, vdwB, NUM_GASES);
        }
        else if (choice == 2)
        {
            runMode2_MultiGasBenchmark(gasNames, vdwA, vdwB, NUM_GASES);
        }
        else if (choice == 3)
        {
            cout << "\nExiting ThermoSim. Thank you for using the analyzer!\n";
        }
        else
        {
            cout << "\n[ERROR] Invalid choice. Please enter 1, 2, or 3.\n\n";
        }

    } while (choice != 3);

    return 0;
}

// ============================================================================
// SUB-PROCESS 1: ISOTHERMAL COMPRESSION SWEEP ([Chart 2])
// ============================================================================
void runMode1_CompressionSweep(const string gasNames[], const double vdwA[],
                               const double vdwB[], int numGases)
{
    int gasChoice = 0;
    double a = 0.0, b = 0.0;
    string selectedGasName = "";

    // [Chart 2] Display gas selection and enter choice
    displayGasSelectionTable(gasNames, vdwA, vdwB, numGases);
    cout << "Select a gas species (1-4 for preset, 5 for Custom Gas): ";
    cin >> gasChoice;

    while (gasChoice < 1 || gasChoice > 5)
    {
        cout << "Invalid selection. Enter 1-5: ";
        cin >> gasChoice;
    }

    // [Chart 2] Check if preset or custom gas is selected
    if (gasChoice >= 1 && gasChoice <= 4)
    {
        selectedGasName = gasNames[gasChoice - 1];
        a = vdwA[gasChoice - 1];
        b = vdwB[gasChoice - 1];
    }
    else
    {
        selectedGasName = "Custom Gas";
        cout << "Enter Van der Waals constant a (Pa*m^6/mol^2, > 0): ";
        cin >> a;
        cout << "Enter Van der Waals constant b (m^3/mol, > 0): ";
        cin >> b;

        // [Chart 2] Loop until both a and b are strictly positive
        while (a <= 0.0 || b <= 0.0)
        {
            cout << "[ERROR] Constants a and b must be positive.\n";
            cout << "Re-enter constant a (Pa*m^6/mol^2): ";
            cin >> a;
            cout << "Re-enter constant b (m^3/mol): ";
            cin >> b;
        }
    }

    // [Chart 2] Input n and T, looping until both are positive
    double n = 0.0, T = 0.0;
    cout << "Enter number of moles n (mol, > 0): ";
    cin >> n;
    cout << "Enter temperature T (Kelvin, > 0): ";
    cin >> T;

    while (n <= 0.0 || T <= 0.0)
    {
        cout << "[ERROR] Both n and T must be positive.\n";
        cout << "Re-enter number of moles n (mol): ";
        cin >> n;
        cout << "Re-enter temperature T (Kelvin): ";
        cin >> T;
    }

    // Compute physical covolume limit n*b in Liters
    double nbLiters = n * b * 1000.0;
    cout << fixed << setprecision(4);
    cout << "  [Note] Minimum physical covolume limit (n*b) = " << nbLiters << " L\n";

    // [Chart 2] Input Vi and Vf, looping until Vi > Vf > n*b
    double vStartL = 0.0, vEndL = 0.0;
    cout << "Enter initial volume Vi (Liters): ";
    cin >> vStartL;
    cout << "Enter final volume Vf (Liters): ";
    cin >> vEndL;

    while (vStartL <= vEndL || vEndL <= nbLiters)
    {
        cout << "[ERROR] Require Vi > Vf and Vf > " << nbLiters << " L.\n";
        cout << "Re-enter initial volume Vi (Liters): ";
        cin >> vStartL;
        cout << "Re-enter final volume Vf (Liters): ";
        cin >> vEndL;
    }

    // 2D Array storing 6 volume points x 7 calculated metrics
    double sweepData[SWEEP_STEPS][7];
    double rmsErrorKpa = 0.0;
    double maxDevPct   = 0.0;
    double maxScaleKpa = 0.0;

    // [Chart 2] Execute 6-point compression sweep via Call-by-Reference
    computeCompressionSweep(n, T, vStartL, vEndL, a, b,
                            sweepData, SWEEP_STEPS,
                            rmsErrorKpa, maxDevPct, maxScaleKpa);

    // [Chart 2] Compute work, classify behavior, and display final summary
    displayMode1Report(selectedGasName, n, T, vStartL, vEndL, a, b,
                       sweepData, SWEEP_STEPS,
                       rmsErrorKpa, maxDevPct, maxScaleKpa);
}

// Call-by-Reference: Populates 2D sweepData array and updates RMS & Max Deviation
void computeCompressionSweep(double n, double T, double vStartL, double vEndL,
                             double a, double b, double sweepData[][7], int steps,
                             double &rmsErrorKpa, double &maxDevPct, double &maxScaleKpa)
{
    double dV = (vStartL - vEndL) / (steps - 1);
    double sumSqDiff = 0.0;
    maxDevPct   = 0.0;
    maxScaleKpa = 0.0;

    // [Chart 2] Loop across 6 volume points
    for (int i = 0; i < steps; i++)
    {
        double currV_L = vStartL - (i * dV);
        double pIdKpa  = calcIdealPressure(n, T, currV_L);
        double pVdwKpa = calcVdwPressure(n, T, currV_L, a, b);
        double zVal    = calcCompressibilityZ(pVdwKpa, currV_L, n, T);

        double diff   = fabs(pIdKpa - pVdwKpa);
        double devPct = (diff / pIdKpa) * 100.0;

        // Store step results in 2D array
        sweepData[i][0] = currV_L;
        sweepData[i][1] = pIdKpa;
        sweepData[i][2] = kpaToAtm(pIdKpa);
        sweepData[i][3] = pVdwKpa;
        sweepData[i][4] = kpaToAtm(pVdwKpa);
        sweepData[i][5] = zVal;
        sweepData[i][6] = devPct;

        sumSqDiff += pow(diff, 2);

        if (devPct > maxDevPct)
            maxDevPct = devPct;

        if (pIdKpa > maxScaleKpa)
            maxScaleKpa = pIdKpa;
        if (pVdwKpa > maxScaleKpa)
            maxScaleKpa = pVdwKpa;
    }

    // [Chart 2] Calculate RMS Deviation after 6 points complete
    rmsErrorKpa = sqrt(sumSqDiff / steps);
}

// Formats and prints Mode 1 diagnostics, dual-unit table, ASCII plot, and work
void displayMode1Report(string gasName, double n, double T, double vStartL,
                        double vEndL, double a, double b,
                        const double sweepData[][7], int steps,
                        double rmsErrorKpa, double maxDevPct, double maxScaleKpa)
{
    // [Chart 2] Calculate Critical Temperature Tc, Pressure Pc, and Boyle Temp Tb
    double tc    = calcCriticalTemp(a, b);
    double pcKpa = calcCriticalPressureKpa(a, b);
    double tb    = calcBoyleTemp(a, b);

    cout << "\n" << setfill('=') << setw(90) << "=" << setfill(' ') << "\n";
    cout << "  ISOTHERMAL COMPRESSION SWEEP: " << gasName
         << " | n = " << fixed << setprecision(2) << n << " mol"
         << " | T = " << T << " K\n";
    cout << "  Critical Point: Tc = " << tc << " K, Pc = " << pcKpa
         << " kPa | Boyle Temp: Tb = " << tb << " K\n";
    cout << setfill('=') << setw(90) << "=" << setfill(' ') << "\n";

    // Liquefaction safety check
    if (T < tc)
    {
        cout << "  [WARNING] Operating temperature (" << T << " K) is below Tc ("
             << tc << " K).\n"
             << "            Gas may liquefy under high compression; single-phase model limited.\n";
        cout << setfill('-') << setw(90) << "-" << setfill(' ') << "\n";
    }

    // Table Header using <iomanip> manipulators
    cout << left  << setw(8)  << "Vol(L)"
         << right << setw(11) << "P_Id(kPa)"
         << setw(10) << "P_Id(atm)"
         << setw(11) << "P_vdW(kPa)"
         << setw(11) << "P_vdW(atm)"
         << setw(7)  << "Z"
         << setw(8)  << "Dev(%)"
         << "  Plot [I=Ideal, R=Real]\n";
    cout << setfill('-') << setw(90) << "-" << setfill(' ') << "\n";

    // Display results from 2D array
    for (int i = 0; i < steps; i++)
    {
        cout << fixed << setprecision(2)
             << left  << setw(8)  << sweepData[i][0]
             << right << setw(11) << sweepData[i][1]
             << setw(10) << sweepData[i][2]
             << setw(11) << sweepData[i][3]
             << setw(11) << sweepData[i][4]
             << setprecision(3)
             << setw(7)  << sweepData[i][5]
             << setprecision(2)
             << setw(7)  << sweepData[i][6] << "%"
             << "  ";
        drawDualPressurePlot(sweepData[i][1], sweepData[i][3], maxScaleKpa, 20);
        cout << "\n";
    }

    // [Chart 2] Calculate Ideal and Real Gas Compression Work
    double wIdeal = calcIdealWork(n, T, vStartL, vEndL);
    double wVdw   = calcVdwWork(n, T, vStartL, vEndL, a, b);

    cout << setfill('-') << setw(90) << "-" << setfill(' ') << "\n";
    cout << fixed << setprecision(2);
    cout << "  RMS Pressure Difference : " << rmsErrorKpa << " kPa ("
         << kpaToAtm(rmsErrorKpa) << " atm) | Peak Deviation: " << maxDevPct << " %\n";
    cout << "  Isothermal Work (Ideal) : " << wIdeal << " J\n";
    cout << "  Isothermal Work (Real)  : " << wVdw << " J\n";
    cout << "  Gas Behavior Class      : ";

    // [Chart 2] Classify gas and behavior
    if (T < tb)
        cout << "Attraction-Dominated (T < Tb, Z < 1; real pressure lower than ideal)\n";
    else
        cout << "Repulsion-Dominated (T >= Tb, Z > 1; real pressure higher than ideal)\n";

    cout << setfill('=') << setw(90) << "=" << setfill(' ') << "\n\n";
}

// ============================================================================
// SUB-PROCESS 2: MULTI-GAS BENCHMARK ([Chart 3])
// ============================================================================
void runMode2_MultiGasBenchmark(const string gasNames[], const double vdwA[],
                                const double vdwB[], int numGases)
{
    double n = 0.0, T = 0.0, vFixedL = 0.0;

    cout << "\n" << setfill('-') << setw(90) << "-" << setfill(' ') << "\n";
    cout << "  MULTI-GAS FIXED CONTAINER INPUTS\n";
    cout << setfill('-') << setw(90) << "-" << setfill(' ') << "\n";

    // [Chart 3] Input Amount of Moles n and Temperature T, looping until n > 0, T > 0
    cout << "Enter amount of moles n (mol, > 0): ";
    cin >> n;
    cout << "Enter temperature T (Kelvin, > 0): ";
    cin >> T;

    while (n <= 0.0 || T <= 0.0)
    {
        cout << "[ERROR] Both n and T must be positive.\n";
        cout << "Re-enter amount of moles n (mol): ";
        cin >> n;
        cout << "Re-enter temperature T (Kelvin): ";
        cin >> T;
    }

    // [Chart 3] Input Fixed Volume Vfixed, looping until Vfixed > 0
    cout << "Enter fixed container volume Vfixed (Liters, > 0): ";
    cin >> vFixedL;

    while (vFixedL <= 0.0)
    {
        cout << "[ERROR] Volume Vfixed must be positive.\n";
        cout << "Re-enter fixed container volume Vfixed (Liters): ";
        cin >> vFixedL;
    }

    string mostNonIdealGas  = "None";
    double highestDeviation = 0.0;

    evaluateMultiGasTable(n, T, vFixedL, gasNames, vdwA, vdwB, numGases,
                          mostNonIdealGas, highestDeviation);
}

// Call-by-Reference: Evaluates all 4 preset gases and tracks highestDeviation
void evaluateMultiGasTable(double n, double T, double vFixedL,
                           const string gasNames[], const double vdwA[],
                           const double vdwB[], int numGases,
                           string &mostNonIdealGas, double &highestDeviation)
{
    // [Chart 3] Calculate Pideal and Patm
    double pIdeal = calcIdealPressure(n, T, vFixedL);
    double pAtm   = kpaToAtm(pIdeal);

    // [Chart 3] Initialize highestDeviation = 0, gasCounter = 0
    highestDeviation = 0.0;
    mostNonIdealGas  = "None (All gases exceeded covolume limit)";
    int gasCounter   = 0;

    cout << "\n" << setfill('=') << setw(90) << "=" << setfill(' ') << "\n";
    cout << "  MULTI-GAS NON-IDEALITY BENCHMARK | n = " << fixed << setprecision(2) << n
         << " mol | T = " << T << " K | Vfixed = " << vFixedL << " L\n";
    cout << "  Ideal Gas Reference Pressure   : " << pIdeal
         << " kPa (" << pAtm << " atm)\n";
    cout << setfill('=') << setw(90) << "=" << setfill(' ') << "\n";

    cout << left  << setw(22) << "Gas Species"
         << right << setw(12) << "P_vdW(kPa)"
         << setw(12) << "P_vdW(atm)"
         << setw(8)  << "Z"
         << setw(9)  << "Dev(%)"
         << "   Deviation Bar (0-50% scale)\n";
    cout << setfill('-') << setw(90) << "-" << setfill(' ') << "\n";

    double vFixedM3 = vFixedL * 0.001; // Convert Liters to m^3

    // [Chart 3] Loop until all 4 preset gases are checked
    while (gasCounter < numGases)
    {
        // Load gas constants a, b for current gasCounter
        double a = vdwA[gasCounter];
        double b = vdwB[gasCounter];

        // [Chart 3] Check if Vfixed > n * b (in m^3)
        if (vFixedM3 > (n * b))
        {
            double pVdw = calcVdwPressure(n, T, vFixedL, a, b);
            double zVal = calcCompressibilityZ(pVdw, vFixedL, n, T);
            double dev  = (fabs(pIdeal - pVdw) / pIdeal) * 100.0;

            // Output gas results row
            cout << left  << setw(22) << gasNames[gasCounter]
                 << right << fixed << setprecision(2)
                 << setw(12) << pVdw
                 << setw(12) << kpaToAtm(pVdw)
                 << setprecision(3)
                 << setw(8)  << zVal
                 << setprecision(2)
                 << setw(8)  << dev << "%"
                 << "   ";
            drawDeviationBar(dev, 20, '*');
            cout << "\n";

            // [Chart 3] Check if Dev > current maximum
            if (dev > highestDeviation)
            {
                highestDeviation = dev;
                mostNonIdealGas  = gasNames[gasCounter];
            }
        }
        else
        {
            cout << left << setw(22) << gasNames[gasCounter]
                 << "   [Invalid Volume for This Gas: Exceeds covolume limit of "
                 << fixed << setprecision(3) << (n * b * 1000.0) << " L]\n";
        }

        // [Chart 3] Increment gasCounter
        gasCounter++;
    }

    // [Chart 3] Output comparison summary and gas with highest deviation
    cout << setfill('-') << setw(90) << "-" << setfill(' ') << "\n";
    if (highestDeviation > 0.0)
    {
        cout << "  Highest Deviation Species : " << mostNonIdealGas
             << " (" << fixed << setprecision(2) << highestDeviation
             << "% departure from Ideal Gas)\n";
    }
    cout << setfill('=') << setw(90) << "=" << setfill(' ') << "\n\n";
}

// ============================================================================
// CALL-BY-VALUE PHYSICS & VISUAL HELPER DEFINITIONS 
// ============================================================================

double kpaToAtm(double pKpa)
{
    return pKpa / KPA_PER_ATM;
}

double calcIdealPressure(double n, double T, double vLiters)
{
    double vM3 = vLiters * 0.001;
    return ((n * R_GAS * T) / vM3) / 1000.0;
}

double calcVdwPressure(double n, double T, double vLiters, double a, double b)
{
    double vM3 = vLiters * 0.001;
    double repulsiveTerm  = (n * R_GAS * T) / (vM3 - (n * b));
    double attractiveTerm = (a * pow(n, 2)) / pow(vM3, 2);
    return (repulsiveTerm - attractiveTerm) / 1000.0;
}

double calcCompressibilityZ(double pVdwKpa, double vLiters, double n, double T)
{
    return ((pVdwKpa * 1000.0) * (vLiters * 0.001)) / (n * R_GAS * T);
}

double calcCriticalTemp(double a, double b)
{
    return (8.0 * a) / (27.0 * R_GAS * b);
}

double calcCriticalPressureKpa(double a, double b)
{
    return (a / (27.0 * pow(b, 2))) / 1000.0;
}

double calcBoyleTemp(double a, double b)
{
    return a / (R_GAS * b);
}

double calcIdealWork(double n, double T, double vStartL, double vEndL)
{
    return n * R_GAS * T * log(vEndL / vStartL);
}

double calcVdwWork(double n, double T, double vStartL, double vEndL, double a, double b)
{
    double vStartM3 = vStartL * 0.001;
    double vEndM3   = vEndL * 0.001;
    double volTerm  = n * R_GAS * T * log((vEndM3 - n * b) / (vStartM3 - n * b));
    double attTerm  = a * pow(n, 2) * ((1.0 / vEndM3) - (1.0 / vStartM3));
    return volTerm + attTerm;
}

void drawDualPressurePlot(double pIdeal, double pVdw, double maxScale, int width)
{
    int posI = static_cast<int>(round((pIdeal / maxScale) * (width - 1)));
    int posR = static_cast<int>(round((pVdw / maxScale) * (width - 1)));

    if (posI < 0) posI = 0;
    if (posI >= width) posI = width - 1;
    if (posR < 0) posR = 0;
    if (posR >= width) posR = width - 1;

    cout << "|";
    for (int c = 0; c < width; c++)
    {
        if (c == posI && c == posR)
            cout << "=";
        else if (c == posI)
            cout << "I";
        else if (c == posR)
            cout << "R";
        else
            cout << " ";
    }
    cout << "|";
}

void drawDeviationBar(double percentage, int maxWidth, char symbol)
{
    int filled = static_cast<int>(round((percentage / 50.0) * maxWidth));
    if (filled < 0) filled = 0;
    if (filled > maxWidth) filled = maxWidth;

    cout << "|";
    for (int i = 0; i < maxWidth; i++)
    {
        if (i < filled)
            cout << symbol;
        else
            cout << " ";
    }
    cout << "|";
}

void displayMainBanner()
{
    cout << setfill('=') << setw(90) << "=" << setfill(' ') << "\n";
    cout << "           THERMOSIM: REAL VS. IDEAL GAS THERMODYNAMICS ANALYZER (C++)\n";
    cout << setfill('=') << setw(90) << "=" << setfill(' ') << "\n";
}

void displayGasSelectionTable(const string gasNames[], const double vdwA[],
                              const double vdwB[], int numGases)
{
    cout << "\n" << setfill('-') << setw(90) << "-" << setfill(' ') << "\n";
    cout << left  << setw(26) << "Preset Gas Species"
         << right << setw(20) << "a (Pa*m^6/mol^2)"
         << setw(20) << "b (m^3/mol)" << "\n";
    cout << setfill('-') << setw(90) << "-" << setfill(' ') << "\n";

    for (int i = 0; i < numGases; i++)
    {
        cout << "[" << (i + 1) << "] " << left << setw(22) << gasNames[i]
             << right << fixed << setprecision(5)
             << setw(20) << vdwA[i]
             << setprecision(7)
             << setw(20) << vdwB[i] << "\n";
    }
    cout << "[5] Custom Gas Species (Enter your own Van der Waals a and b constants)\n";
    cout << setfill('-') << setw(90) << "-" << setfill(' ') << "\n";
}