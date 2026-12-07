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
#include <sstream>
#include <stdexcept>
#include <climits>
#include "Heap.h"
#include "Edge.h"
#include <fstream>
using namespace std;

template <typename T>
class Graph {
private:
    vector<T> vertices;
    vector<vector<Edge>> adjList;
    vector<string> buildTraversal(vector<bool>& visited, vector<string>& order);
    int findVertex(T vertex);
public:
    Graph() {};
    void addVertex(T vertex);
    void addEdge(Edge edge);
    void removeVertex(T vertex);
    void removeEdge(Edge edge);
    void printTrain();
    void printCar();
    vector<string> BFS(T vertex);
    vector<string> DFS(T vertex);
    void DijkstraTrainDist(T vertex);
    void DijkstraTrainTime(T vertex);
    void DijkstraCarDist(T vertex);
    void DijkstraCarTime(T vertex);
    void generateAdjFile(const string& fileName);
};

template <typename T>
vector<string> Graph<T>::buildTraversal(vector<bool>& visited, vector<string>& order) {
    vector<string> result = order;

    vector<string> unvisited;
    for (size_t i = 0; i < vertices.size(); ++i) {
        if (!visited[i]) {
            unvisited.push_back(vertices[i]);
        }
    }

    sort(unvisited.begin(), unvisited.end());

    ostringstream lastCell;
    lastCell << "No alcanzables: ";
    if (unvisited.empty()) {
        lastCell << "-";
    } else {
        for (size_t i = 0; i < unvisited.size(); ++i) {
            if (i > 0) {
                lastCell << ", ";
            }
            lastCell << unvisited[i];
        }
    }

    result.push_back(lastCell.str());
    return result;
}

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
vector<string> Graph<T>::BFS(T vertex) {
    vector<bool> status(vertices.size(), false);
    vector<string> order;
    queue<int> q;
    int index = findVertex(vertex);
    if (index != -1) {
        q.push(index);
        status[index] = true;
        while (!q.empty()) {
            index = q.front();
            cout << vertices[index] << " ";
            q.pop();
            order.push_back(vertices[index]);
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
    } else {
        cout << "NOTHING\n";
    }
    return buildTraversal(status, order);
}

template <typename T>
vector<string> Graph<T>::DFS(T vertex) {
    vector<bool> status(vertices.size(), false);
    vector<string> order;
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
                order.push_back(vertices[index]);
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
    return buildTraversal(status, order);
}

template <typename T>
void Graph<T>::DijkstraTrainDist(T vertex) {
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

            if (currentDistance != INT_MAX && currentDistance + neighbor.trainDist < distances[neighborIndex]) {
                // Si la nueva distancia es menor que la distancia almacenada, actualiza la distancia y agrega el vecino al heap
                distances[neighborIndex] = currentDistance + neighbor.trainDist;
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
void Graph<T>::DijkstraTrainTime(T vertex) {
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

            if (currentDistance != INT_MAX && currentDistance + neighbor.trainTime < distances[neighborIndex]) {
                // Si la nueva distancia es menor que la distancia almacenada, actualiza la distancia y agrega el vecino al heap
                distances[neighborIndex] = currentDistance + neighbor.trainTime;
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
void Graph<T>::DijkstraCarDist(T vertex) {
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

            if (currentDistance != INT_MAX && currentDistance + neighbor.carDist < distances[neighborIndex]) {
                // Si la nueva distancia es menor que la distancia almacenada, actualiza la distancia y agrega el vecino al heap
                distances[neighborIndex] = currentDistance + neighbor.carDist;
                minHeap.push({distances[neighborIndex], neighborIndex});
            }
        }
    }
}


template <typename T>
void Graph<T>::DijkstraCarDist(T vertex) {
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

            if (currentDistance != INT_MAX && currentDistance + neighbor.carTime < distances[neighborIndex]) {
                // Si la nueva distancia es menor que la distancia almacenada, actualiza la distancia y agrega el vecino al heap
                distances[neighborIndex] = currentDistance + neighbor.carTime;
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
void Graph<T>::printCar() {
    for (int i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << ": ";
        for (int j = 0; j < adjList[i].size(); j++) {
            cout << adjList[i][j].target << "-" << adjList[i][j].carDist;
            if (j < adjList[i].size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

template <typename T>
void Graph<T>::printTrain() {
    for (int i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << ": ";
        for (int j = 0; j < adjList[i].size(); j++) {
            cout << adjList[i][j].target << "-" << adjList[i][j].trainDist;
            if (j < adjList[i].size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

// funcion para convertir minutos a formato HH:MM
string minutesToHHMM(int totalMinutes) {
    int h = totalMinutes / 60;
    int m = totalMinutes % 60;
    ostringstream oss;
    oss << h << ":" << (m < 10 ? "0" : "") << m;
    return oss.str();
}

template <typename T>
void Graph<T>::generateAdjFile(const string& fileName) {
    ofstream file;
    file.open(fileName, ofstream::out | fstream::trunc);

    if (file.is_open()) {
        // ordenamos los vértices alfabéticamente y obtenemos sus índices
        vector<size_t> sortedCityIndices(vertices.size());
        for (size_t i = 0; i < vertices.size(); ++i) {
            sortedCityIndices[i] = i;
        }

        // ordenamos los índices de las ciudades según el nombre de la ciudad
        sort(sortedCityIndices.begin(), sortedCityIndices.end(),
             [this](size_t a, size_t b) { return vertices[a] < vertices[b]; });

        // iteramos sobre los índices ordenados para imprimir las ciudades y sus aristas
        for (size_t idxPos = 0; idxPos < sortedCityIndices.size(); ++idxPos) {
            // obtenemos el índice original de la ciudad ordenada
            size_t i = sortedCityIndices[idxPos];

            // ordenamos las aristas por el nombre del destino
            vector<Edge> sortedEdges = adjList[i];
            sort(sortedEdges.begin(), sortedEdges.end(),
                 [](const Edge& a, const Edge& b) { return a.target < b.target; });

            cout << vertices[i] << " -> ";
            file << vertices[i] << " -> ";

            // iteramos sobre las aristas ordenadas para imprimir la información de cada arista
            for (size_t j = 0; j < sortedEdges.size(); ++j) {
                // obtenemos la arista actual
                const auto& edge = sortedEdges[j];
            
                // boleans para verificar si los datos de tren o carro están vacíos
                bool trainEmpty = edge.trainTime <= 0 || edge.trainDist <= 0;
                bool carEmpty = edge.carTime <= 0 || edge.carDist <= 0;

                // construimos la cadena de salida para la arista
                ostringstream entry;
                entry << edge.target << " (tren ";
                // si los datos de tren están vacíos, mostramos un guion, de lo contrario mostramos el tiempo y la distancia
                if (trainEmpty) {
                    entry << "-";
                } else {
                    entry << minutesToHHMM(edge.trainTime) << " " << edge.trainDist << " km";
                }

                // agregamos los datos de carro a la cadena de salida
                entry << " | carro ";
                // si los datos de carro están vacíos, mostramos un guion, de lo contrario mostramos el tiempo y la distancia
                if (carEmpty) {
                    entry << "-";
                } else {
                    entry << minutesToHHMM(edge.carTime) << " " << edge.carDist << " km";
                }
                entry << ")";

                // si no es la última arista, agregamos una coma y un espacio
                if (j < sortedEdges.size() - 1) {
                    entry << ", ";
                }

                // imprimimos la cadena de salida en la consola y en el archivo
                cout << entry.str();
                file << entry.str();
            }

            cout << "\n";
            file << "\n";
        }
    } else {
        cout << "Error al abrir el archivo" << endl;
    }

    file.close();
}

#endif /* Graph_h */