// Daniel Gómez Guerrero
// A01572201

#ifndef Ruta_h
#define Ruta_h

#include <string>
#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
#include <chrono> 
#include <algorithm>
using namespace std;

struct Log {
    // Atributos
    string origin;
    string destiny;
    string timeTrain;
    int distTrain;
    string timeCar;
    int distCar;
    string key;
    string rawLog;
    int freq;

    // Constructor
    Log() {
        origin = "";
        destiny = "";
        timeTrain = "";
        distTrain = 0;
        timeCar = "";
        distCar = 0;
        key = "";
        rawLog = "";
        freq = 0;
    };

    // Métodos
    // Método para arreglar el tiempo
    string arrangeTime(string time) {
        // creamos un stringstream con el tiempo
        stringstream timeStream(time);

        // creamos un vector de strings para guardar los segmentos del tiempo
        string segment;
        vector<string> segments;

        // iteramos mientras haya segmentos en el tiempo
        while (getline(timeStream, segment, ':')) {
            // agregamos el segmento al vector de segmentos
            segments.push_back(segment);
        }

         // validamos si hay 2 segmentos
        if (segments.size() != 2) {
            return time;
        }

        // iteramos hasta que cada segmento tenga 2 digitos
        for (int i = 0; i < segments.size(); i++) {
            // si el segmento tiene menos de 2 digitos, agregamos un cero a la izquierda
            while (segments[i].length() < 2) {
                // agregamos un cero a la izquierda del segmento
                segments[i] = "0" + segments[i];
            }
        }

        // retornamos el tiempo arreglado
        return segments[0] + segments[1];
    };

    // Sobrecarga de operadores
    bool operator>(const Log &other) const {
        return key > other.key;
    };

    bool operator<(const Log &other) const {
        return key < other.key;
    };

    bool operator==(const Log &other) const {
        return key == other.key;
    };

    bool operator!=(const Log &other) const {
        return key != other.key;
    };

    bool operator>=(const Log &other) const {
        return key >= other.key;
    };

    bool operator<=(const Log &other) const {
        return key <= other.key;
    };
};


#endif /* Ruta_h */