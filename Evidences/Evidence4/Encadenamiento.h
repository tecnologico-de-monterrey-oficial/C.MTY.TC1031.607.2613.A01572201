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
        int count = 0;
        int comparisons = 0;
        int rehashes = 0;
        int largestList = 0;
        vector<list<string>> table;

        bool isPrime(int n);
        int nextPrime(int start);
        int hashFunction(string data);
        void rehash(int newSize);
    public:
        Encadenamiento(int cm);
        bool insert(string data);
        pair<bool, int> search(string data);
        void remove(string data);
        void stats();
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

bool Encadenamiento::isPrime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;

    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }
    return true;
}

int Encadenamiento::nextPrime(int start) {
    int candidate = (start < 2) ? 2 : start;
    while (!isPrime(candidate)) {
        ++candidate;
    }
    return candidate;
}

void Encadenamiento::rehash(int newSize) {
    // guarda lo existente
    int oldSize = m;
    vector<list<string>> oldTable = move(table);

    // usa el primo mas cercano >= 2*m 
    m = nextPrime(newSize);
    // reinicia la cuenta
    count = 0;
    // crea la tabla de nuevo
    table.assign(m, list<string>());

    // reasigna los elementos de la tabla
    for (int i = 0; i < oldSize; ++i) {
        for (const string& item : oldTable[i]) {
            insert(item);
        }
    }

    rehashes++;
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

    int listSize = table[index].size();

    // rehash cuando a = n/m supera 0.75
    if (static_cast<double>(count + 1) / m > 0.75) {
        rehash(m * 2);
        index = hashFunction(data);
    }

    // pone la llave en el indice establecido
    table[index].push_back(data);

    // actualiza valores para estadisticas
    if(listSize > largestList) largestList = listSize;
    count++;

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
    count--;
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

void Encadenamiento::stats() {
    cout << "========Estadisticas=======\n";
    cout << "m: " << m << endl;
    cout << "n: " << count << endl;
    cout << "a: " << (double)count/m << endl;
    cout << "Casillas Vacias: " << m - count << endl;
    cout << "Lista Mas Larga: " << largestList << endl;
    cout << "Numero de Rehashes: " << rehashes << endl;
    cout << endl;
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