// Daniel Gómez Guerrero
// A01572201

#include "Ruta.h"
#include "Encadenamiento.h"
#include "Graph.h"

struct invalidRuta {
    size_t position;
    string reason;
};

// función para recortar espacios en blanco al inicio y al final de un string
string trimStr(const string& s) {
    size_t i = 0;
    while (i < s.size() && isspace(s[i])) i++;
    size_t j = s.size();
    while (j > i && isspace(s[j - 1])) j--;
    return s.substr(i, j - i);
}

// valida si un string representa un entero positivo y lo asigna a outVal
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

// Valida una fila del CSV (6 columnas) y llena un objeto Ruta
bool validateRutaObject(vector<string>& col, Ruta& obj, string& reason) {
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

        if (tParts.size() != 2 || tParts[0].empty() || tParts[1].empty() != 2) {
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

    // Llenar el objeto Ruta
    obj.origin = originStr;
    obj.destiny = destinyStr;
    obj.timeTrain = timeTrainStr.empty() ? "" : obj.arrangeTime(timeTrainStr);
    obj.distTrain = dTrain;
    obj.timeCar = timeCarStr.empty() ? "" : obj.arrangeTime(timeCarStr);
    obj.distCar = dCar;
    obj.key = originStr + "-" + destinyStr;

    // si todas las validaciones pasaron, retornamos true
    return true;
}

int main() {
    
}