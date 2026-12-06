// Daniel Gómez Guerrero
// A01572201

#ifndef Encadenamiento_h
#define Encadenamiento_h

#include <iostream>
#include <vector>
#include <list>
#include <string>
using namespace std;

class Encadenamiento {
    private:
        int m;
        int hashFunction(string data);
        vector<list<string>> table;
        int comparisons = 0;
    public:
        Encadenamiento(int cm);
        bool insert(string data);
        pair<bool, int> search(string data);
        void remove(string data);
        void print();
};

Encadenamiento::Encadenamiento(int cm) {
    m = cm > 0 ? cm : 1;
    table.assign(m, list<string>());
}

int Encadenamiento::hashFunction(string data) {
    // quitamos la letra A de la matricula
    data.erase(0, 1);
    // creamos la variable num y almacenamos la matricula sin la A como entero
    int num = stoi(data);
    // regresamos num % m
    return (num % m);
}

bool Encadenamiento::insert(string data) {
    // obtiene el indice de la llave
    int index = hashFunction(data);

    for (string actual : table[index]) {
        // rechaza matriculas repetidas
        if (actual == data) {
            return false;
        }
    }

    // pone la llave en el indice establecido
    table[index].push_back(data);
    return true;
}

pair<bool, int> Encadenamiento::search(string data) {
    comparisons = 0;
    // obtiene el indice de la llave
    int index = hashFunction(data);
    // si la lista esta vacia, regresa false y 0 comparaciones
    if (table[index].empty()) {
        return {false, comparisons};
    }
    // busca la llave en el indice establecido
    for (string actual : table[index]) {
        // aumenta el numero de comparaciones
        comparisons++;
        if (actual == data) {
            // si se encuentra, regresa true y el numero de comparaciones hechas
            return {true, comparisons};
        }
    }
    // si no se encuentra, regresa false y el numero de comparaciones hechas
    return {false, comparisons};
}

void Encadenamiento::remove(string data) {
    // obtiene el indice de la llave
    int index = hashFunction(data);
    // busca la llave en el indice establecido
    for (auto l = table[index].begin(); l != table[index].end(); ++l) {
        if (*l == data) {
            // si se encuentra, la elimina
            table[index].erase(l);
            return;
        }
    }
    // si no se encuentra, lanza una excepción
    throw "Element not found";
}

void Encadenamiento::print() {
    for (int i = 0; i < m; i++) {
        cout << "[" << i << "]: ";
        if (table[i].empty()) {
            cout << "";
        } else {
            for (auto l = table[i].begin(); l != table[i].end(); ++l) {
                if (l != table[i].begin()) {
                    cout << " -> ";
                }
                cout << *l;
            }
        }
        cout << endl;
    }
}


#endif /* Encadenamiento_h */