#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>

//  structure to hold muon data
struct Muon {
    double E, px, py, pz;
    int charge;
};

int main() {
    // 1. OPEN THE FILE
    std::ifstream file("Dimuon_DoubleMu.csv");
    if (!file.is_open()) {
        std::cerr << "Error: Could not open the CSV file!" << std::endl;
        return 1;
    }

    std::cout << "Analyzing events... " << std::endl;

    // 2. PREPARE OUTPUT FILE
    std::ofstream outputFile("mass_results.txt");

    std::string line;
    // Skip the first line (the header)
    std::getline(file, line);

    int count = 0;

    // 3. LOOP THROUGH DATA
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string val;
        std::vector<std::string> row; // Fixed: added std::

        // Split by comma
        while (std::getline(ss, val, ',')) {
            row.push_back(val);
        }

        // Ensure the row has enough columns
        if (row.size() < 20) continue; 

        // 4. EXTRACT DATA
        Muon m1, m2;
        
        try {
            // Convert strings to numbers
            m1.E  = std::stod(row[3]);
            m1.px = std::stod(row[4]);
            m1.py = std::stod(row[5]);
            m1.pz = std::stod(row[6]);
            m1.charge = std::stoi(row[10]);

            m2.E  = std::stod(row[12]);
            m2.px = std::stod(row[13]);
            m2.py = std::stod(row[14]);
            m2.pz = std::stod(row[15]);
            m2.charge = std::stoi(row[19]);
        } catch (...) {
            continue; // Skip bad lines
        }

        // 5. CALCULATE INVARIANT MASS
        // Formula: M = sqrt( (E1+E2)^2 - ||p1+p2||^2 )
        double sumE = m1.E + m2.E;
        double sumPx = m1.px + m2.px;
        double sumPy = m1.py + m2.py;
        double sumPz = m1.pz + m2.pz;

        double pSquared = sumPx*sumPx + sumPy*sumPy + sumPz*sumPz;
        double massSquared = sumE*sumE - pSquared;

        if (massSquared > 0) {
            double mass = std::sqrt(massSquared);
            
            // Save to file if it looks like  (60 to 120 GeV)
            if (mass > 60 && mass < 120) {
                outputFile << mass << "\n";
            }
        }
        count++;
    }

    std::cout << "Done! Processed " << count << " events." << std::endl;
    std::cout << "Results saved to 'mass_results.txt'." << std::endl;

    return 0;
}