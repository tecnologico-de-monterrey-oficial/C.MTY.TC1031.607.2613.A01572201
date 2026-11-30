// Daniel Gómez Guerrero
// A01572201

#ifndef Log_h
#define Log_h

#include <string>
#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
#include <map>
#include <chrono> 
#include <algorithm>
using namespace std;

struct Log {
    // Atributos
    string year;
    string month;
    string day;
    string time;
    string ip;
    string log;
    string key;
    string rawLog;
    string rawIp;
    int freq;

    // Constructor
    Log() {
        year = "";
        month = "";
        day = "";
        time = "";
        ip = "";
        log = "";
        key = "";
        rawIp = "";
        freq = 0;
    };

    // Métodos
    // Método para arreglar la IP agregando ceros a la izquierda
    string arrangeIp(string ip) {
        // creamos un stringstream con la ip
        stringstream ipStream(ip);

        // creamos un vector de strings para guardar los segmentos de la ip
        string segment;
        vector<string> segments;

        // iteramos mientras haya segmentos en la ip
        while (getline(ipStream, segment, '.')) {
            // agregamos el segmento al vector de segmentos
            segments.push_back(segment);
        }

        // validamos si hay 4 segmentos
        if (segments.size() != 4) {
            return ip;
        }

        // iteramos hasta que cada segmento tenga 3 digitos
        for (int i = 0; i < segments.size(); i++) {
            // si el segmento tiene menos de 3 digitos, agregamos ceros a la izquierda
            while (segments[i].length() < 3) {
                // agregamos un cero a la izquierda del segmento
                segments[i] = "0" + segments[i];
            }
        }

        // retornamos la ip arreglada
        return segments[0] + segments[1] + segments[2] + segments[3];
    };

    static string ipDots(const string& arranged) {
        // Validamos que la cadena tenga 12 caracteres
        if (arranged.size() != 12) return arranged;
        string segment;
        // iteramos hasta tener 4 segmentos
        for (int i = 0; i < 4; i++) {
            // Convertimos cada segmento de 3 dígitos a un número entero para eliminar ceros a la izquierda
            int val = stoi(arranged.substr(i * 3, 3));
            // Agregamos el valor al resultado, seguido de un punto si no es el último segmento
            segment += to_string(val);
            // Agregamos un punto después de cada segmento, excepto el último
            if (i < 3) segment += ".";
        }
        return segment;
    }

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

         // validamos si hay 3 segmentos
        if (segments.size() != 3) {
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
        return segments[0] + segments[1] + segments[2];
    };

    // Método para crear la clave única del log
    string createKey(string year, string month, string day, string time, string ip) {
        return year + month + day + time + ip;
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

struct LogHeap {
    bool operator()(const Log& a, const Log& b) const {
        if (a.freq != b.freq) {
            return a.freq < b.freq; // mayor freq tiene mayor prioridad en MaxHeap
        }
        return a.ip > b.ip; // menor IP numérica tiene mayor prioridad si empatan
    }
};

#endif /* Log_h */