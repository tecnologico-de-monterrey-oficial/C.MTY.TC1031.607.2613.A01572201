// Daniel Gómez Guerrero
// A01572201

#include "BST.h"
#include "Log.h"
#include "Heap.h"
#include "json.hpp"
#include "cmath"

using json = nlohmann::json;

struct invalidLog {
    size_t position;
    string reason;
};

int Log2(int n) {
    if (n <= 0) return 0;
    return static_cast<int>(ceil(log2(static_cast<double>(n))));
}

// validamos si es un numero valido
bool isValidNumber(const string& s, int& number) {
    // si la cadena está vacía, no es un número válido
    if (s.empty()) return false;
    // verificamos si todos los caracteres son dígitos
    for (unsigned char c : s) {
        // si encontramos un caracter que no es dígito, retornamos false
        if (!isdigit(c)) return false;
    }
    try {
        // convertimos la cadena a un número entero
        number = stoi(s);
    } catch (...) {
        // si ocurre una excepción (por ejemplo, desbordamiento), retornamos false
        return false;
    }
    // retornamos true si es un número válido
    return true;
}

// validamos si es año bisiesto
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// validamos cantidad de dias del mes
int daysInMonth(int monthNum, int year) {
    switch (monthNum) {
        // meses con 31 dias
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        // meses con 30 dias
        case 4: case 6: case 9: case 11:
            return 30;
        // mes con 28 o 29 dias
        case 2:
            return isLeapYear(year) ? 29 : 28;
        default:
            return 0;
    }
}

// Validamos IP con 4 octetos entre 0 y 255
bool isValidIp (const string& ipStr, string& reason) {
    vector<string> ipParts;
    stringstream ipStream(ipStr);
    string seg;
    // mientras haya segmentos en la IP, los agregamos al vector ipParts
    while (getline(ipStream, seg, '.')) {
        ipParts.push_back(seg);
    }
    // validamos si la IP termina con '.' lo cual es invalido
    if (!ipStr.empty() && ipStr.back() == '.') {
        reason = "IP mal formada: '" + ipStr + "'";
        return false;
    }
    // validamos que haya exactamente 4 octetos y que cada octeto sea un número válido en el rango correcto
    if (ipParts.size() != 4) {
        reason = "IP no tiene 4 octetos: '" + ipStr + "'";
        return false;
    }
    // iteramos sobre cada octeto y validamos que sea un número válido en el rango [0-255]
    for (const auto& oct : ipParts) {
        int octVal = 0;
        if (!isValidNumber(oct, octVal) || octVal < 0 || octVal > 255) {
            reason = "Octeto de IP fuera de rango [0-255]: '" + ipStr + "'";
            return false;
        }
    }

    return true;
}

// Validamos que todos los campos requeridos estén presentes y sean del tipo correcto
bool validateLogObject(const json& obj, string& reason, string& monthNumStr) {
    static const map<string, pair<string, int>> months {
        // creamos un mapa con los valores de los meses y su valor en número
        {"Jan", {"01", 1}}, {"Feb", {"02", 2}}, {"Mar", {"03", 3}},
        {"Apr", {"04", 4}}, {"May", {"05", 5}}, {"Jun", {"06", 6}},
        {"Jul", {"07", 7}}, {"Aug", {"08", 8}}, {"Sep", {"09", 9}},
        {"Oct", {"10", 10}}, {"Nov", {"11", 11}}, {"Dec", {"12", 12}}
    };

    // creamos dos vectores con los campos requeridos
    const vector<string> stringFields = {"month", "time", "ip", "message"};
    for (const auto& f : stringFields) {
        // verificamos si el campo está presente y es de tipo string
        if (!obj.contains(f) || !obj[f].is_string()) {
            // si no está presente o no es de tipo string, retornamos false y la razón
            reason = "Falta el campo '" + f + "' o no es de tipo texto";
            return false;
        }
    }

    const vector<string> intFields = {"day", "year"};
    for (const auto& f : intFields) {
        // verificamos si el campo está presente y es de tipo int
        if (!obj.contains(f) || !obj[f].is_number_integer()) {
            // si no está presente o no es de tipo int, retornamos false y la razón
            reason = "Falta el campo '" + f + "' o no es un entero";
            return false;
        }
    }

    // obtenemos los valores de los campos
    string month = obj["month"].get<string>();
    int day = obj["day"].get<int>();
    int year = obj["year"].get<int>();
    string timeStr = obj["time"].get<string>();
    string ipStr = obj["ip"].get<string>();
    string msgStr = obj["message"].get<string>();

    // Validamos mes, día y año
    auto m = months.find(month);
    if (m == months.end()) {
        // si el mes no es válido, retornamos false y la razón
        reason = "Mes invalido: '" + month + "'";
        return false;
    }
    // obtenemos el valor numérico del mes y su representación en cadena
    monthNumStr = m->second.first;
    int monthNum = m->second.second;

    // validamos que el año y el día sean números válidos y estén en el rango correcto
    if (year < 1900 || year > 2100) {
        reason = "Año invalido: '" + to_string(year) + "'";
        return false;
    }
    if (day < 1 || day > daysInMonth(monthNum, year)) {
        reason = "Dia invalido (" + to_string(day) + ") para " + month + " " + to_string(year);
        return false;
    }

    // Validamos hora HH:MM:SS en rango [00-23]:[00-59]:[00-59]
    vector<string> tParts;
    stringstream tStream(timeStr);
    string seg;
    // separamos la hora en segmentos usando ':' como delimitador
    while (getline(tStream, seg, ':')) {
        tParts.push_back(seg);
    }
    int hh = 0, mm = 0, ss = 0;
    // validamos si la hora termina con ':' lo cual es invalido
    if (!timeStr.empty() && timeStr.back() == ':') {
        reason = "Hora mal formada: '" + timeStr + "'";
        return false;
    }
    // validamos que haya exactamente 3 segmentos y que cada segmento sea un número válido en el rango correcto
    if (tParts.size() != 3 ||
        !isValidNumber(tParts[0], hh) || !isValidNumber(tParts[1], mm) || !isValidNumber(tParts[2], ss) ||
        hh < 0 || hh > 23 || mm < 0 || mm > 59 || ss < 0 || ss > 59) {
        reason = "Hora fuera de rango o invalida: '" + timeStr + "'";
        return false;
    }

    // Validamos IP con 4 octetos entre 0 y 255
    if (!isValidIp(ipStr, reason)) {
        return false;
    }

    // Validamos que el mensaje no esté vacío o contenga solo espacios en blanco
    bool hasNonSpace = any_of(msgStr.begin(), msgStr.end(), [](unsigned char ch) {
        return !isspace(ch);
    });
    if (!hasNonSpace) {
        reason = "El mensaje esta vacio";
        return false;
    }

    // si todas las validaciones pasaron, retornamos true
    return true;
}

string monthValues(string month) {
    // creamos un mapa con los valores de los meses y su valor en número
    // para convertir el mes a número
    static const map<string, string> convert {
        {"Jan", "01"}, {"Feb", "02"}, {"Mar", "03"}, {"Apr", "04"}, {"May", "05"}, {"Jun", "06"},
        {"Jul", "07"}, {"Aug", "08"}, {"Sep", "09"}, {"Oct", "10"}, {"Nov", "11"}, {"Dec", "12"}
    };
    // buscamos el mes en el mapa y retornamos su valor en número, si no se encuentra retornamos "00"
    auto it = convert.find(month);
    return (it != convert.end()) ? it->second : "00";
};

void generateFile(const string& fileName, const vector<Log>& list, int inicio, int fin) {
    // creamos un archivo con el nombre fileName
    ofstream file;

    // abrimos el archivo en modo escritura y truncado
    file.open(fileName, ofstream::out | fstream::trunc);

    // si el archivo se abrió correctamente, escribimos los logs en el archivo
    if (file.is_open()) {
        // iteramos desde inicio hasta fin
        for (int i = inicio; i <= fin; i++) {
            // escribimos el log en la posición i en el archivo
            file << list[i].rawLog << endl;
        }
    } else {
        // si el archivo no se abrió correctamente, imprimimos un mensaje de error
        cout << "Error al abrir el archivo" << endl;
    }

    // cerramos el archivo
    file.close();
}

int main() {
    // archivo de entrada
    ifstream fileIn("log607-3.json");
    // verificamos que el archivo se haya abierto correctamente
    if (!fileIn.is_open()) {
        cout << "Error al abrir log607-3.json" << endl;
        return 1;
    }

    // definir archivos de salida
    string outputFile1 = "output608-1.out";
    string outputFile2 = "output608-2.out";

    // objetos para almacenar los logs
    Heap<Log, greater<Log>> minHeapLogs;
    Heap<Log, less<Log>> maxHeapLogs;
    BST<string> ipBST;

    // mapa para almacenar la ip original por la ip arreglada
    map<string, string> rawIpByArranged;

    // vectores para almacenar los logs
    vector<Log> sortLogs1, sortLogs2;

    // variables para parcear el archivo JSON
    json dataJson;
    fileIn >> dataJson;

    // variables para contar los registros leídos y válidos, y para almacenar los registros inválidos
    size_t totalRead = 0;
    size_t validCount = 0;
    vector<invalidLog> invalidLogs;

    // ciclo para leer el archivo línea por línea
    for (size_t i = 0; i < dataJson.size(); i++) {
        totalRead++;
        const auto& logJson = dataJson[i];

        string reason;
        string monthNumStr;
        // validamos si los logs son validos
        if (!validateLogObject(logJson, reason, monthNumStr)) {
            invalidLogs.push_back(invalidLog{i + 1, reason});
            continue;
        }

        // extraemos los datos del log
        string month = logJson.at("month").get<string>();
        int dayInt = logJson.at("day").get<int>();
        int yearInt = logJson.at("year").get<int>();
        string time = logJson.at("time").get<string>();
        string ip = logJson.at("ip").get<string>();
        string message = logJson.at("message").get<string>();

        string day = to_string(dayInt);
        string year = to_string(yearInt);
        string dayKey = (dayInt < 10 ? "0" : "") + day;

        // creamos un objeto Log y le asignamos los datos
        Log log;
        log.month = month;
        log.day = day;
        log.year = year;
        log.time = time;
        log.ip = ip;
        log.log = message;
        log.rawIp = ip;

        // arreglamos la IP y el tiempo
        log.ip = log.arrangeIp(ip);
        log.time = log.arrangeTime(time);

        // creamos el rawLog con los datos originales
        log.rawLog = month + " " + day + " " + year + " " + time + " " + ip + " " + message;

        // creamos la clave única del log
        log.key = log.createKey(year, monthValues(month), dayKey, log.time, log.ip);

        // agregamos el log a los heaps y al BST
        minHeapLogs.push(log);
        maxHeapLogs.push(log);
        ipBST.insert(log.ip);

        if (rawIpByArranged.find(log.ip) == rawIpByArranged.end()) {
            rawIpByArranged[log.ip] = ip;
        }

        validCount++;
    }

    cout << "\nRegistros leidos: " << totalRead << endl;
    cout << "Registros validos: " << validCount << endl;
    cout << "Registros invalidos: " << invalidLogs.size() << endl;
    if (!invalidLogs.empty()) {
        cout << "Detalle de registros invalidos:" << endl;
        for (const auto& inv : invalidLogs) {
            cout << "  - Posicion " << inv.position << ": " << inv.reason << endl;
        }
    }

    // inicializamos variables para menu
    int option = -1;
    string ipSearch;
    string prediction;
    auto startTime = chrono::high_resolution_clock::now();
    auto endTime = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count();

    // ciclo para mostrar el menú y procesar las opciones
    while (option != 5) {
        cout << "\nQue accion desea realizar?" << endl;
        cout << "1. Ordenar de mayor a menor (MaxHeap)." << endl;
        cout << "2. Ordenar de menor a mayor (MinHeap)." << endl;
        cout << "3. Top 10 de IPs con mas registros (MaxHeap)." << endl;
        cout << "4. Busqueda por IP con BST." << endl;
        cout << "5. Salir." << endl;
        cin >> option;
        cin.ignore(); // Ignoramos el salto de línea pendiente en el buffer

        switch (option) {
            case 1: {
                sortLogs1.clear();
                // creamos una copia temporal del maxHeapLogs para no perder los datos
                Heap<Log, less<Log>> tempMax = maxHeapLogs;
                int heapHeight = tempMax.height();
                // reiniciamos el contador de comparaciones del heap temporal
                tempMax.resetComparisons();

                // iniciamos el tiempo
                startTime = chrono::high_resolution_clock::now();

                // extraemos los logs del maxHeapLogs y los guardamos en sortLogs1
                while (!tempMax.empty()) {
                    sortLogs1.push_back(tempMax.pop());
                }

                // detenemos el tiempo
                endTime = chrono::high_resolution_clock::now();

                // calculamos la diferencia y actualizamos la bandera de ordenamiento
                duration = chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count();

                // pedimos al usuario que haga una predicción sobre el crecimiento del número de comparaciones
                cout << "\nComo crecera el numero de comparaciones si el archivo tuviera el doble de registros (igual, el doble, un poco mas del doble, cuatro veces)?" << endl;
                getline(cin, prediction); // Usamos getline para capturar la predicción completa, incluyendo espacios

                string predictionAnswer = "un poco mas del doble"; // Respuesta correcta para la predicción

                // generamos el archivo de salida con los logs ordenados de mayor a menor
               if (!sortLogs1.empty()) {
                    generateFile(outputFile1, sortLogs1, 0, static_cast<int>(sortLogs1.size()) - 1);
                }

                cout << "Archivo generado: " << outputFile1 << endl;

                cout << "\n--- RESULTADOS ---" << endl;
                cout << "Altura del heap: " << heapHeight << endl;
                cout << "Tiempo: " << duration << " milisegundos" << endl;
                cout << "Numero de comparaciones: " << tempMax.getComparisons() << endl;

                // verificamos si la predicción fue exacta
                if(predictionAnswer == prediction) cout << "Tu prediccion fue correcta." << endl;
                else cout << "Tu prediccion no fue correcta. La respuesta correcta es: " << predictionAnswer << endl;
                cout << "------------------\n" << endl;

                break;
            }
            
            case 2: {
                sortLogs2.clear();
                // creamos una copia temporal del minHeapLogs para no perder los datos
                Heap<Log, greater<Log>> tempMin = minHeapLogs;
                int heapHeight = tempMin.height();
                // reiniciamos el contador de comparaciones del heap temporal
                tempMin.resetComparisons();

                // iniciamos el tiempo
                startTime = chrono::high_resolution_clock::now();

                // extraemos los logs del minHeapLogs y los guardamos en sortLogs2
                while (!tempMin.empty()) {
                    sortLogs2.push_back(tempMin.pop());
                }

                 // detenemos el tiempo
                endTime = chrono::high_resolution_clock::now();

                // calculamos la diferencia y actualizamos la bandera de ordenamiento
                duration = chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count();

                // pedimos al usuario que haga una predicción sobre el crecimiento del número de comparaciones
                cout << "\nComo crecera el numero de comparaciones si el archivo tuviera el doble de registros (igual, el doble, un poco mas del doble, cuatro veces)?" << endl;
                getline(cin, prediction); // Usamos getline para capturar la predicción completa, incluyendo espacios

                string predictionAnswer = "un poco mas del doble"; // Respuesta correcta para la predicción

                // generamos el archivo de salida con los logs ordenados de menor a mayor
               if (!sortLogs2.empty()) {
                    generateFile(outputFile2, sortLogs2, 0, static_cast<int>(sortLogs2.size()) - 1);
                }

                cout << "Archivo generado: " << outputFile2 << endl;

                // preparamos e imprimimos la información detallada de la corrida
                cout << "\n--- RESULTADOS ---" << endl;
                cout << "Altura del heap: " << heapHeight << endl;
                cout << "Tiempo: " << duration << " milisegundos" << endl;
                cout << "Numero de comparaciones: " << tempMin.getComparisons() << endl;

                // verificamos si la predicción fue exacta
                if(predictionAnswer == prediction) cout << "Tu prediccion fue correcta." << endl;
                else cout << "Tu prediccion no fue correcta. La respuesta correcta es: " << predictionAnswer << endl;
                cout << "------------------\n" << endl;

                break;
            }
            
            case 3: {
                vector<pair<string, int>> bstEntries;
                ipBST.collectCounts(bstEntries);
                Heap<Log, LogHeap> ipHeap;

                for (const auto& entry : bstEntries) {
                    Log item;
                    item.ip = entry.first; // IP arreglada de 12 dígitos para desempate numérico exacto
                    item.freq = entry.second;
                    auto itRaw = rawIpByArranged.find(entry.first);
                    item.rawIp = (itRaw != rawIpByArranged.end()) ? itRaw->second : Log::ipDots(entry.first);
                    ipHeap.push(item);
                }

                vector<Log> extracted;
                // extraemos los logs del ipHeap y los guardamos en extracted
                while (!ipHeap.empty()) {
                    extracted.push_back(ipHeap.pop());
                }

                cout << "\nTop 10 de IPs con mas registros:\n";
                // mostramos las 10 IPs con más registros
                for (int i = 0; i < 10 && i < static_cast<int>(extracted.size()); i++) {
                    cout << "IP: " << extracted[i].rawIp << " - Registros: " << extracted[i].freq << endl;
                }

                // verificamos si hay empate en el lugar 10
                if (extracted.size() > 10) {
                    int tenthFreq = extracted[9].freq;
                    int extraTied = 0;
                    for (size_t i = 10; i < extracted.size(); i++) {
                        if (extracted[i].freq == tenthFreq) {
                            extraTied++;
                        } else {
                            break;
                        }
                    }
                    
                    if (extraTied > 0) {
                        cout << "Hay " << extraTied << " IP" << (extraTied == 1 ? "" : "s")
                             << " mas con " << tenthFreq << " registros fuera del top 10." << endl;
                    }
                }

                break;
            }

            case 4: {
                cout << "Ingrese la IP a buscar en el BST: ";
                getline(cin, ipSearch);

                string ipReason;
                if (!isValidIp(ipSearch, ipReason)) {
                    cout << "\nFormato de IP invalido (" << ipReason << "). Intente con formato X.X.X.X (0-255 por octeto).\n";
                    break;
                }

                // arreglamos la IP ingresada por el usuario para que coincida con el formato de las claves en el BST
                string arrangedSearch = Log().arrangeIp(ipSearch);

                // buscamos la IP en el BST y obtenemos el resultado
                searchResult res = ipBST.search(arrangedSearch);

                int n = ipBST.size();
                int L = Log2(n);

                if (res.found) {
                    cout << "\nLa IP " << ipSearch << " tiene " << res.count << " registros\n";
                } else {
                    cout << "\nLa IP " << ipSearch << " no fue encontrada en el BST.\n";
                }

                cout << "Comparaciones realizadas durante la busqueda: " << res.comparisons << endl;
                cout << "Altura del BST: " << ipBST.height() << endl;

                if (n > 0) {
                    if (res.comparisons <= L) {
                        cout << "Comparacion: dentro o por debajo de log2(n) ("
                             << res.comparisons << " <= " << L << ")." << endl;
                    } else {
                        cout << "Comparacion: por encima de log2(n) ("
                             << res.comparisons << " > " << L << ")." << endl;
                    }
                }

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