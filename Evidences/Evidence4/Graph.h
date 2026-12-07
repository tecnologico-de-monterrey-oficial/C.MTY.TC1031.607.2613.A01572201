// Daniel Gómez Guerrero
// A01572201

#ifndef Graph_h
#define Graph_h

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <climits>
#include "Heap.h"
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
void Graph<T>::removeVertex(T vertex) {
    // Encuentra el índice del vértice a eliminar
    int index = findVertex(vertex);
    // Si el vértice existe, lo elimina del vector de vértices y de la lista de adyacencia
    if (index != -1) {
        // Elimina el vértice del vector de vértices y de la lista de adyacencia
        vertices.erase(vertices.begin() + index);
        // Elimina todas las aristas que tengan como destino el vértice eliminado
        adjList.erase(adjList.begin() + index);
        // Elimina todas las aristas que tengan como fuente el vértice eliminado
        for (auto& edges : adjList) {
            edges.erase(remove_if(edges.begin(), edges.end(),
                                  [vertex](const Edge& edge) { return edge.target == vertex; }),
                        edges.end());
        }
    } else {
        throw invalid_argument("El vertice no existe");
    }
}

template <typename T>
void Graph<T>::removeEdge(Edge edge) {
    // Encuentra el índice del vértice fuente
    int sourceIndex = findVertex(edge.source);
    // Si el vértice fuente existe, elimina la arista de la lista de adyacencia
    if (sourceIndex != -1) {
        // Elimina la arista de la lista de adyacencia del vértice fuente
        auto& edges = adjList[sourceIndex];
        // Elimina todas las aristas que tengan como destino el vértice objetivo
        edges.erase(remove_if(edges.begin(), edges.end(),
                              [edge](const Edge& e) { return e.target == edge.target; }),
                    edges.end());
    } else {
        throw invalid_argument("El vertice fuente no existe");
    }
}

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
    // Encuentra el índice del vértice inicial
    int index = findVertex(vertex);
    // Si el vértice no existe, lanza una excepción
    if (index == -1) {
        throw invalid_argument("El vertice no existe");
    }

    // Inicializa un vector de distancias con valores infinitos y establece la distancia del vértice inicial a 0
    vector<int> distances(vertices.size(), INT_MAX);
    distances[index] = 0;

    // Crea un min-heap para almacenar los vértices y sus distancias
    Heap<pair<int, int>, greater<pair<int, int>>> minHeap;
    minHeap.push({0, index});

    // Mientras el heap no esté vacío, continúa explorando
    while (!minHeap.empty()) {
        // Obtiene y extrae el vértice con la distancia más corta del heap
        pair<int, int> current = minHeap.pop();
        // Obtiene la distancia actual del vértice
        int currentDistance = current.first;
        int currentIndex = current.second;

        // Si la distancia actual es mayor que la distancia almacenada, continúa con el siguiente vértice
        if (currentDistance > distances[currentIndex]) {
            continue;
        }

        // Explora los vecinos del vértice actual
        for (auto neighbor : adjList[currentIndex]) {
            // Calcula la distancia desde el vértice inicial hasta el vecino a través del vértice actual
            int neighborIndex = findVertex(neighbor.target);
            if (neighborIndex == -1) {
                continue;
            }

            if (currentDistance != INT_MAX && currentDistance + neighbor.weight < distances[neighborIndex]) {
                // Si la nueva distancia es menor que la distancia almacenada, actualiza la distancia y agrega el vecino al heap
                distances[neighborIndex] = currentDistance + neighbor.weight;
                minHeap.push({distances[neighborIndex], neighborIndex});
            }
        }
    }

    cout << "Distancias desde el vertice " << vertex << ":" << endl;
    // Imprime las distancias desde el vértice inicial a todos los demás vértices
    for (size_t i = 0; i < vertices.size(); ++i) {
        cout << vertices[i] << ": ";
        if (distances[i] == INT_MAX) {
            cout << "infinito" << endl;
        } else {
            cout << distances[i] << endl;
        }
    }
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