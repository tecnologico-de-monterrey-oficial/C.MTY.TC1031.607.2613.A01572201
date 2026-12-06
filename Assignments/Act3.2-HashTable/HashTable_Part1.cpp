// Daniel Gómez Guerrero
// A01572201

#include "Encadenamiento.h"
#include "SondeoLineal.h"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

static string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

int main() {
    string filename = "Students.csv";
    ifstream file(filename);

    if (!file.is_open()) {
        cerr << "Error: could not open file '" << filename << "'\n";
        return 1;
    }

    int tableSize = 31;
    SondeoLineal linealTable(tableSize);
    Encadenamiento chainTable(tableSize);

    string line;
    bool firstLine = true;
    while (getline(file, line)) {
        // Take first column if comma-separated, then trim whitespace / '\r'
        size_t commaPos = line.find(',');
        string rawField = (commaPos == string::npos) ? line : line.substr(0, commaPos);
        string value = trim(rawField);

        if (value.empty()) continue;

        if (firstLine) {
            firstLine = false;
            if (value == "matricula" || value == "Matricula" || value == "id" || value == "ID") {
                continue;
            }
        }

        // Insert into SondeoLineal
        try {
            linealTable.insert(value);
        } catch (const exception& e) {
            cerr << "[SondeoLineal] Skipped '" << value << "': " << e.what() << "\n";
        }

        // Insert into Encadenamiento
        try {
            if (!chainTable.insert(value)) {
                cerr << "[Encadenamiento] Duplicate skipped: '" << value << "'\n";
            }
        } catch (const exception& e) {
            cerr << "[Encadenamiento] Skipped '" << value << "': " << e.what() << "\n";
        }
    }

    cout << "=== Sondeo Lineal ===\n";
    linealTable.print();

    cout << "\n=== Encadenamiento ===\n";
    chainTable.print();

    // Sample lookup on both structures
    string query = "A01572201";
    try {
        auto [pos, probes] = linealTable.search(query);
        cout << "\n[SondeoLineal] Found " << query << " at index " << pos
             << " (" << probes << " probes)\n";
    } catch (const exception& e) {
        cout << "\n[SondeoLineal] " << query << ": " << e.what() << "\n";
    }

    auto [found, comps] = chainTable.search(query);
    cout << "[Encadenamiento] " << query << ": "
         << (found ? "found" : "not found") << " (" << comps << " comparisons)\n";

    return 0;
}