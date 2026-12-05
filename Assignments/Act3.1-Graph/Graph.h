// Daniel Gómez Guerrero
// A01572201

#ifndef Graph_h
#define Graph_h

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include "Edge.h"
using namespace std;

template <typename T>
class Graph {
private:
    vector<T> vertices;
    vector<vector<Edge> > adjList;
    int findVertex(T vertex);
public:
    Graph() {};
    void addVertex(T vertex);
    void addEdge(Edge edge);
    void removeVertex(T vertex);
    void removeEdge(Edge edge);
    void print();
    void BFS(T vertex);
    void DFS(T vertex);
    void Dijkstra(T vertex);
};

template <typename T>
int Graph<T>::findVertex(T vertex) {
    // Busca el vértice y devuelve su posición dentro del vector.
    auto it = find(vertices.begin(), vertices.end(), vertex);
    if (it != vertices.end()) {
        return it - vertices.begin();
    }
    return -1;
}

template <typename T>
void Graph<T>::addVertex(T vertex) {
    if (findVertex(vertex) == -1) {
        vertices.push_back(vertex);
        adjList.push_back(vector<Edge>()); // <-
    } else {
        throw invalid_argument("el vértice ya existe");
    }
}

template <typename T>
void Graph<T>::addEdge(Edge edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);

    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }

    adjList[sourceIndex].push_back(edge);
}

template <typename T>
void Graph<T>::BFS(T vertex) {
    vector<bool> status(vertices.size(), false);
    queue<int> q;
    int index = findVertex(vertex);
    if (index != -1) {
        q.push(index);
        status[index] = true;
        while (!q.empty()) {
            index = q.front();
            cout << vertices[index] << " ";
            q.pop();
            for (auto neighbor : adjList[index]) {
                int neighborIndex = findVertex(neighbor.target);
                // voy a asumir que existe
                if (!status[neighborIndex]) {
                    q.push(neighborIndex);
                    status[neighborIndex] = true;
                }
            }
        }
        cout << endl;
    }
}

template <typename T>
void Graph<T>::DFS(T vertex) {
    vector<bool> status(vertices.size(), false);
    stack<int> s;
    // Encuentra el índice del vértice inicial
    int index = findVertex(vertex);
    // Si el vértice existe, inicia la búsqueda en profundidad
    if (index != -1) {
        // Marca el vértice inicial como visitado y lo agrega a la pila
        s.push(index);
        // Mientras la pila no esté vacía, continúa explorando
        while (!s.empty()) {
            // Obtiene el vértice en la parte superior de la pila y lo elimina
            index = s.top();
            s.pop();
            // Si el vértice no ha sido visitado, lo marca como visitado y lo imprime
            if (!status[index]) {
                cout << vertices[index] << " ";
                status[index] = true;
                // Agrega los vecinos del vértice actual a la pila para su exploración
                for (auto neighbor : adjList[index]) {
                    int neighborIndex = findVertex(neighbor.target);
                    // voy a asumir que existe
                    if (!status[neighborIndex]) {
                        s.push(neighborIndex);
                    }
                }
            }
        }
        cout << endl;
    }
}

template <typename T>
void Graph<T>::Dijkstra(T vertex) {

}

template <typename T>
void Graph<T>::print() {
    for (int i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << ": ";
        for (int j = 0; j < adjList[i].size(); j++) {
            cout << adjList[i][j].target << "-" << adjList[i][j].weight;
            if (j < adjList[i].size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

#endif /* Graph_h */