// Daniel Gómez Guerrero
// A01572201

#ifndef SondeoLineal_h
#define SondeoLineal_h

#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <stdexcept>
using namespace std;

class SondeoLineal {
    private:
        int m;
        vector<vector<string>> table;
        int hashFunction(string data);
    public:
        
        SondeoLineal(int cm);
        void insert(string data);
        pair<int, int> search(string data);
        void remove(string data);
        void print();
};

SondeoLineal::SondeoLineal(int cm){
    m = cm > 0 ? cm : 1;
    table.assign(m, {"-1", "VACIA"});
}

int SondeoLineal::hashFunction(string data) {
    if (data.size() != 9) {
        throw invalid_argument("No es una matricula");
    }

    data.erase(0, 1);
    int a = stoi(data);
    int h = a % m;
    return h < 0 ? h + m : h;
}

void SondeoLineal::insert(string data) {
    // obtiene el indice de la llave
    int startIndex = hashFunction(data);
    // el valor del primer borrado encontrado en un sondeo
    int firstDeleted = -1;

    // sondeo para localizar espacio vacio o borrado
    for (int offset = 0; offset < m; ++offset) {
        int index = (startIndex + offset) % m;

        // termina el sondeo e incerta el dato en el 
        // primer borrado o en el indice vacio
        if (table[index][1] == "VACIA") {
            int target = (firstDeleted != -1) ? firstDeleted : index;
            table[target][0] = data;
            table[target][1] = "OCUPADA";
            return;
        }

        // guarda el primer indice borrado
        if (table[index][1] == "BORRADA") {
            if (firstDeleted == -1) {
                firstDeleted = index;
            }
            continue;
        }

        // detecta si se repite el dato
        if (table[index][0] == data) {
            return;
        }
    }

    // si hay un valor borrado, coloca el valor nuevo ahi
    if (firstDeleted != -1) {
        table[firstDeleted][0] = data;
        table[firstDeleted][1] = "OCUPADA";
        return;
    }

    // arroja excepcion si la tabla esta llena
    throw overflow_error("Hash table llena");
}

pair<int, int> SondeoLineal::search(string data) {
    // obtiene el indice de la llave
    int startIndex = hashFunction(data);
    int count = 0;

    // busca la llave en el indice establecido
    for (int offset = 0; offset < m; ++offset) {
        int index = (startIndex + offset) % m;
        ++count;

        if (table[index][1] == "VACIA") {
            break;
        }

        if (table[index][1] == "OCUPADA" && table[index][0] == data) {
            return {index, count};
        }
    }

    // si no se encuentra lanza una excepcion
    throw runtime_error("Element not found");
}

void SondeoLineal::remove(string data) {
    // obtiene el indice de la llave
    int startIndex = hashFunction(data);

    // busca la llave en el indice establecido
    for (int offset = 0; offset < m; ++offset) {
        int index = (startIndex + offset) % m;
        for (int i = 0; i < table[index].size(); ++i) {
            if (table[index][0] == data) {
                    table[index][0] = "-1";
                    table[index][1] = "BORRADA";
                
                return;
            }
        }
    }

    // si no se encuentra, lanza una excepción
    throw runtime_error("Element not found");
}

void SondeoLineal::print() {
    for (int i = 0; i < m; ++i) {
        if (table[i].size() >= 2) {
            cout << "[" << i << "] " << table[i][0] << " - " << table[i][1] << "\n";
        } else if (table[i].size() == 1) {
            cout << "[" << i << "] " << table[i][0] << " - OCUPADO\n";
        } else {
            cout << "[" << i << "] -1 - VACIO\n";
        }
    }
}



#endif /* SondeoLineal_h */