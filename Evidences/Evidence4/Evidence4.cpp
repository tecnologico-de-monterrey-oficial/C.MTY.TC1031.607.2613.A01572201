// Daniel Gómez Guerrero
// A01572201

#include "Encadenamiento.h"
#include "Graph.h"
#include "Ruta.h"
#include "Normalize.h"
#include "Heap.h"
#include <fstream>

// funcion para convertir tiempo en formato HH:MM a minutos
int timeToMinutes(const string& hhmm, int fallback = 0) {
    if (hhmm.size() < 4) return fallback;
    try {
        int h = stoi(hhmm.substr(0, hhmm.size() - 2));
        int m = stoi(hhmm.substr(hhmm.size() - 2));
        if (h < 0 || m < 0 || m > 59) return fallback;
        return h * 60 + m;
    } catch (...) {
        return fallback;
    }
}

Graph<string> createGraph(const vector<Ruta>& rutas, const vector<string>& uniqueCities) {
    Graph<string> graph;

    // agremamos los vertices al grafo
    for (const auto& city : uniqueCities) {
        graph.addVertex(city);
    }

    // agregamos las aristas al grafo
    for (const auto& ruta : rutas) {
        int tDist = ruta.distTrain;
        int cDist = ruta.distCar;
        int tTime = ruta.timeTrain.empty() ? 0 : timeToMinutes(ruta.timeTrain, 0);
        int cTime = ruta.timeCar.empty()   ? 0 : timeToMinutes(ruta.timeCar, 0);

        Edge edge(ruta.origin, ruta.destiny, tDist, cDist, tTime, cTime);
        graph.addEdge(edge);
    }

    return graph;
}

void generateFile(const string& fileName, const vector<string>& cities) {
    // creamos un archivo con el nombre fileName
    ofstream file;

    // abrimos el archivo en modo escritura y truncado
    file.open(fileName, ofstream::out | fstream::trunc);

    // si el archivo se abrió correctamente, escribimos los logs en el archivo
    if (file.is_open()) {
        // iteramos desde inicio hasta fin
        for(int i = 0; i < cities.size(); i++){
            file << cities[i] << "\n";
        }
    } else {
        // si el archivo no se abrió correctamente, imprimimos un mensaje de error
        cout << "Error al abrir el archivo" << endl;
    }

    // cerramos el archivo
    file.close();
}

struct invalidRuta {
    size_t position;
    string reason;
};

string trimStr(const string& s) {
    size_t i = 0;
    while (i < s.size() && isspace(s[i])) i++;
    size_t j = s.size();
    while (j > i && isspace(s[j - 1])) j--;
    return s.substr(i, j - i);
}

bool positiveInt(const string& s, int& outVal) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit(c)) return false;
    }
    try {
        outVal = stoi(s);
        return outVal >= 0;
    } catch (...) {
        return false;
    }
}

struct CitySortItem {
    string original;
    string normalized;
};

struct CityCompareAsc {
    bool operator()(const CitySortItem& a, const CitySortItem& b) const {
        if (a.normalized != b.normalized) {
            return a.normalized < b.normalized;
        }
        return a.original < b.original;
    }
};

// Valida una fila del CSV (6 columnas) y llena un objeto Ruta
bool validateRutaObject(vector<string>& col, Ruta& obj, string& reason, Encadenamiento& hash) {
    if (col.size() != 6) {
        reason = "Número de campos inválido: " + to_string(col.size());
        return false;
    }

    // obtenemos los valores de los campos
    string originStr    = trimStr(col[0]);
    string destinyStr   = trimStr(col[1]);
    string timeTrainStr = trimStr(col[2]);
    string distTrainStr = trimStr(col[3]);
    string timeCarStr   = trimStr(col[4]);
    string distCarStr   = trimStr(col[5]);
    

    // verificamos origen y destino no vacíos y distintos
    if (originStr.empty() || destinyStr.empty()) {
        reason = "Falta 'origin' o 'destiny' (campo vacio)";
        return false;
    }

    if (originStr == destinyStr) {
        reason = "El origen y el destino no pueden ser iguales ('" + originStr + "')";
        return false;
    }

    // verificamos que los datos de carro y tren no estén vacíos a la vez
    bool trainEmpty = timeTrainStr.empty() || distTrainStr.empty();
    bool carEmpty   = timeCarStr.empty() || distCarStr.empty();
    if (trainEmpty && carEmpty) {
        reason = "Faltan datos de tren y carro (ambos vacíos)";
        return false;
    }

    // Validamos hora HH:MM en rango [00-23]:[00-59]
    auto validateTime = [&](const string& timeStr, const string& campo) -> bool {
        if (timeStr.empty()) {
            reason = "Hora vacia en '" + campo + "'";
            return false;
        }

        if (timeStr.back() == ':') {
            reason = "Hora mal formada en '" + campo + "': '" + timeStr + "'";
            return false;
        }

        vector<string> tParts;
        stringstream tStream(timeStr);
        string seg;

        while (getline(tStream, seg, ':')) {
            tParts.push_back(trimStr(seg));
        }

        if (tParts.size() != 2 || tParts[0].empty() || tParts[1].empty()) {
            reason = "Hora invalida en '" + campo + "': '" + timeStr + "'";
            return false;
        }

        // validamos que los segmentos sean números válidos en el rango correcto
        try {
            int hh = stoi(tParts[0]);
            int mm = stoi(tParts[1]);
            if (hh < 0 || hh > 23 || mm < 0 || mm > 59) {
                reason = "Hora fuera de rango en '" + campo + "': '" + timeStr + "'";
                return false;
            }
        } catch (const exception&) {
            reason = "Hora no válida en '" + campo + "': '" + timeStr + "'";
            return false;
        }

        return true;
    };

    int dTrain = 0;
    int dCar = 0;

    // Validamos los datos de tren y carro si no están vacíos
    if (!trainEmpty) {
        if (!timeTrainStr.empty() && !validateTime(timeTrainStr, "timeTrain")) {
            return false;
        }

        if (!distTrainStr.empty() && !positiveInt(distTrainStr, dTrain)) {
            reason = "Distancia de tren no válida: '" + distTrainStr + "'";
            return false;
        }
    }

    if (!carEmpty) {
        if (!timeCarStr.empty() && !validateTime(timeCarStr, "timeCar")) {
            return false;
        }

        if (!distCarStr.empty() && !positiveInt(distCarStr, dCar)) {
            reason = "Distancia de carro no válida: '" + distCarStr + "'";
            return false;
        }
    }

    // Validamos que la ruta (origen->destino sea unica)
    string key = normalize(originStr) + "->" + normalize(destinyStr);
    if(!hash.search(key).first){
        hash.insert(key, 0);
    } else {
        reason = "Ruta duplicada (origen -> destino ya existe): '" + originStr + " -> " + destinyStr + "'";
        return false;
    };

    // Llenar el objeto Ruta
    obj.origin = normalize(originStr);
    obj.destiny = normalize(destinyStr);
    obj.timeTrain = timeTrainStr.empty() ? "" : obj.arrangeTime(timeTrainStr);
    obj.distTrain = dTrain;
    obj.timeCar = timeCarStr.empty() ? "" : obj.arrangeTime(timeCarStr);
    obj.distCar = dCar;
    obj.key = key;

    // si todas las validaciones pasaron, retornamos true
    return true;
}

int main() {
    // abrimos el archivo CSV
    string filename = "EuropeCities2026.csv";
    ifstream file(filename);

    if (!file.is_open()) {
        cerr << "Error: could not open file '" << filename << "'\n";
        return 1;
    }

    // definir archivos de salida
    string outputFile1 = "output602-1.out";
    string outputFile2 = "output602-2.out";
    string outputFile3 = "output602-3.out";
    string outputFile4 = "output602-4.out";

    // inicializamos los vectores para almacenar rutas válidas e inválidas
    vector<Ruta> rutas;
    vector<invalidRuta> invalidRutas;

    // inicializamos hash table para almacenar ciudades únicas
    Encadenamiento hash(11);

    // inicializamos vectores para almacenar las ciudades originales y normalizadas
    vector<string> ogCities;
    vector<string> normalizedCities;

    // inicializamos vector para almacenar las rutas válidas
    vector<string> bfsVector;
    vector<string> dfsVector;

    // Leemos el archivo
    string line;
    size_t rowNumber = 0;
    bool isFirstLine = true;

    auto addUniqueCity = [&](const string& city) {
        if (find(ogCities.begin(), ogCities.end(), city) == ogCities.end()) {
            ogCities.push_back(city);
            normalizedCities.push_back(normalize(city));
        }
    };

    while (getline(file, line)) {
        ++rowNumber;

        // Strip '\r' for Windows-formatted CSVs and skip empty lines
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (trimStr(line).empty()) {
            continue;
        }

        // Skip header row
        if (isFirstLine) {
            isFirstLine = false;
            if (line.rfind("City A,", 0) == 0) {
                continue;
            }
        }

        // Split CSV line into 6 columns (preserving trailing empty fields)
        vector<string> cols;
        stringstream ss(line);
        string cell;
        while (getline(ss, cell, ',')) {
            cols.push_back(cell);
        }
        if (!line.empty() && line.back() == ',') {
            cols.push_back("");
        }

        Ruta rutaObj;
        string reason;
        if (validateRutaObject(cols, rutaObj, reason, hash)) {
            rutas.push_back(rutaObj);
            addUniqueCity(rutaObj.origin);
            addUniqueCity(rutaObj.destiny);
        } else {
            invalidRutas.push_back({rowNumber, reason});
        }
    }

    file.close();

    Graph<string> graph = createGraph(rutas, normalizedCities);

    int option = -1;
    while (option != 5) {
        cout << "\nQue accion desea realizar?" << endl;
        cout << "1. Ciudades en orden alfabetico." << endl;
        cout << "2. Lista de adyacencias." << endl;
        cout << "3. Recorridos del grafo." << endl;
        cout << "4. Rutas entre dos ciudades." << endl;
        cout << "5. Salir." << endl;
        cin >> option;
        cin.ignore(); // Ignoramos el salto de línea pendiente en el buffer

        switch (option) {
            case 1: {
                vector<CitySortItem> sortedCities;
                sortedCities.reserve(ogCities.size());
                for (size_t i = 0; i < ogCities.size(); ++i) {
                    sortedCities.push_back({ogCities[i], normalizedCities[i]});
                }

                Heap<CitySortItem, CityCompareAsc> cityHeap(CityCompareAsc{});
                cityHeap.heapSort(sortedCities, CityCompareAsc{});

                vector<string> cityOutputLines;
                cityOutputLines.reserve(sortedCities.size());

                cout << "\nCiudades ordenadas alfabeticamente:\n";
                for (const auto& item : sortedCities) {
                    cout << item.original << " (" << item.normalized << ")\n";
                    cityOutputLines.push_back(item.original);
                }

                generateFile(outputFile1, cityOutputLines);
                break;
            }
            
            case 2: {
                graph.generateAdjFile(outputFile2);
                hash.stats();
                break;
            }

            case 3: {
                string start;

                // pidemos al usuario que ingrese las ciudades de origen
                cout << "Ingrese la ciudad de origen: ";
                getline(cin, start);

                // si la ciudad de origen no existe, pedimos que ingrese otra ciudad
                start = normalize(start);
                while (find(normalizedCities.begin(), normalizedCities.end(), start) == normalizedCities.end()) {
                    cout << "La ciudad de origen no existe. Ingrese otra ciudad: ";
                    getline(cin, start);
                }

                try{
                    // realizamos el recorrido BFS y DFS desde la ciudad de inicio
                    bfsVector = graph.BFS(start);
                    generateFile(outputFile3, bfsVector);
                    dfsVector = graph.DFS(start);
                    generateFile(outputFile4, dfsVector);
                } catch(exception& e){
                    cout << e.what() << '\n';
                }

                break;
            }

            case 4: {
                string start, end, prediction;

                // pidemos al usuario que ingrese las ciudades de origen y destino
                cout << "Ingrese la ciudad de origen: ";
                getline(cin, start);
                // si la ciudad de origen no existe, pedimos que ingrese otra ciudad
                while (find(normalizedCities.begin(), normalizedCities.end(), start) == normalizedCities.end()) {
                    cout << "La ciudad de origen no existe. Ingrese otra ciudad: ";
                    getline(cin, start);
                    start = normalize(start);
                }

                cout << "Ingrese la ciudad de destino: ";
                getline(cin, end);
                // si la ciudad de destino no existe, pedimos que ingrese otra ciudad
                while (find(normalizedCities.begin(), normalizedCities.end(), end) == normalizedCities.end()) {
                    cout << "La ciudad de destino no existe. Ingrese otra ciudad: ";
                    getline(cin, end);
                    end = normalize(end);
                }

                if (start == end) {
                    cout << "La ciudad de origen y destino no pueden ser iguales." << endl;
                    break;
                }

                cout << "La ruta mas corta y la mas rapida seran la misma? Sera mas rapido el tren o el carro? (inserte su prediccion): ";
                getline(cin, prediction);

                graph.DijkstraCarTime(start, end);

                break;
            }

            case 5:
                // salimos del programa
                cout << "Saliendo del programa..." << endl;
                return 0;

            default: 
                cout << "Opcion no valida. Intente de nuevo." << endl;
                option = -1; // reiniciamos la opción para que el ciclo continue
                break;
        }
    }
}