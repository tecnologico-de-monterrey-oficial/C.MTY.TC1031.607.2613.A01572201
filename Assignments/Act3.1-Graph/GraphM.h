// Daniel Gómez Guerrero
// A01572201

#ifndef GraphM_h
#define GraphM_h

#include <string>
#include <iostream>
using namespace std;

// Dirigido y Ponderado
template <typename T>
class GraphM {
    private:
        int matrix[8][8];
        T vertices[8];
        int size;
        int findVertex(T vertex);
    public:
        GraphM();
        void addVertex(T vertex);
        void addEdge(T source, T target, int weight);
        void removeVertex(T vertex);
        void removeEdge(T source, T target);
        void print();
        void BFS(T vertex);
        void DFS(T vertex);
        void Dijkstra(T vertex);
};

// constructor
template <typename T>
GraphM<T>::GraphM() {
    for (int i = 0; i < 8; i++) {
        vertices[i] = T();
        for (int j = 0; j < 8; j++) {
            matrix[i][j] = 0;
        }
    }
    size = 0;
}

// encuentra el vertice y regresa la posicion
template <typename T>
int GraphM<T>::findVertex(T vertex) {
    for (int i = 0; i < size; i++) {
        if (vertices[i] == vertex) {
            return i;
        }
    }
    return -1;
}

// agrega un vertice al grafo
template <typename T>
void GraphM<T>::addVertex(T vertex) {
    // validamos que no este llena la matriz
    if (size < 8) {
        // si se pueden agregar vertices
        // agrega al arreglo de vertices el vértice nuevo
        vertices[size] = vertex;
        // incrementar size
        size++;
    } else {
        throw out_of_range("La matriz ya esta llena");
    }
}

// agregar una arista
template <typename T>
void GraphM<T>::addEdge(T source, T target, int weight) {
    // valido que los vertices existan
    int sourceIndex = findVertex(source);
    int targetIndex = findVertex(target);
    if (sourceIndex != -1 && targetIndex != -1) {
        matrix[sourceIndex][targetIndex] = weight;
    } else {
        throw invalid_argument("La fuente o el destino no existen");
    }
}

// imprime la matriz de adyacencia
template <typename T>
void GraphM<T>::print() {
    cout << "\t";
    for (int i = 0; i < size; i++) {
        cout << vertices[i] << "\t";
    }
    cout << endl;

    for (int i = 0; i < size; i++) {
        cout << vertices[i] << "\t";
        for (int j = 0; j < size; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
}


#endif // GraphM_h