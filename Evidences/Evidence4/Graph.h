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
#include <iomanip>
using namespace std;

template <typename T>
class Graph {
private:
    vector<T> vertices;
    vector<vector<Edge>> adjList;
    vector<string> buildTraversal(vector<bool>& visited, vector<string>& order);
    int findVertex(T vertex);

    struct DijkstraInfo {
        bool reachable = false;
        int total = INT_MAX;
        int routes = 0;
        vector<T> path;
    };

    template <typename WeightFn>
    DijkstraInfo runDijkstra(T origin, T dest, bool hasDest, bool isTime, const string& label, WeightFn getWeight);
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
    void DijkstraTrainDist(T vertex, T dest = T());
    void DijkstraTrainTime(T vertex, T dest = T());
    void DijkstraCarDist(T vertex, T dest = T());
    void DijkstraCarTime(T vertex, T dest = T());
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
template <typename WeightFn>
typename Graph<T>::DijkstraInfo Graph<T>::runDijkstra(
    T vertex, T dest, bool hasDest, bool isTime, const string& label, WeightFn getWeight) {
    DijkstraInfo info;
    int index = findVertex(vertex);
    if (index == -1) {
        throw invalid_argument("El vertice no existe");
    }

    int destIndex = hasDest ? findVertex(dest) : -1;
    if (hasDest && destIndex == -1) {
        throw invalid_argument("El vertice destino no existe");
    }

    size_t n = vertices.size();
    vector<int> distances(n, INT_MAX);
    vector<int> parent(n, -1);
    vector<int> routeCount(n, 0);

    distances[index] = 0;
    routeCount[index] = 1;

    Heap<pair<int, int>, greater<pair<int, int>>> minHeap;
    minHeap.push({0, index});

    while (!minHeap.empty()) {
        pair<int, int> current = minHeap.pop();
        int currentDistance = current.first;
        int currentIndex = current.second;

        if (currentDistance > distances[currentIndex]) {
            continue;
        }

        for (const auto& neighbor : adjList[currentIndex]) {
            int w = getWeight(neighbor);
            if (w <= 0) continue; // ignora modos sin dato o inválidos

            int neighborIndex = findVertex(neighbor.target);
            if (neighborIndex == -1) continue;

            if (currentDistance != INT_MAX) {
                int newDist = currentDistance + w;
                if (newDist < distances[neighborIndex]) {
                    distances[neighborIndex] = newDist;
                    parent[neighborIndex] = currentIndex;
                    routeCount[neighborIndex] = routeCount[currentIndex];
                    minHeap.push({newDist, neighborIndex});
                } else if (newDist == distances[neighborIndex]) {
                    routeCount[neighborIndex] += routeCount[currentIndex];
                }
            }
        }
    }

    if (!hasDest) {
        cout << "Distancias desde el vertice " << vertex << ":" << endl;
        for (size_t i = 0; i < n; ++i) {
            cout << vertices[i] << ": ";
            if (distances[i] == INT_MAX) {
                cout << "infinito" << endl;
            } else if (isTime) {
                cout << (distances[i] / 60) << ":" << setw(2) << setfill('0') << (distances[i] % 60) << endl;
            } else {
                cout << distances[i] << " km" << endl;
            }
        }
        return info;
    }

    cout << "\n[" << label << "] " << vertex << " -> " << dest << endl;
    if (distances[destIndex] == INT_MAX) {
        cout << "No hay ruta disponible. Rutas posibles: 0" << endl;
        return info;
    }

    for (int curr = destIndex; curr != -1; curr = parent[curr]) {
        info.path.push_back(vertices[curr]);
    }
    reverse(info.path.begin(), info.path.end());
    info.reachable = true;
    info.total = distances[destIndex];
    info.routes = routeCount[destIndex];

    cout << "Ruta: ";
    for (size_t i = 0; i < info.path.size(); ++i) {
        if (i > 0) cout << " -> ";
        cout << info.path[i];
    }
    cout << endl;

    if (isTime) {
        cout << "Total: " << (info.total / 60) << ":" << setw(2) << setfill('0') << (info.total % 60) << " h:mm" << endl;
    } else {
        cout << "Total: " << info.total << " km" << endl;
    }
    cout << "Rutas posibles: " << info.routes << endl;

    return info;
}

template <typename T>
void Graph<T>::DijkstraTrainDist(T vertex, T dest) {
    runDijkstra(vertex, dest, dest != T(), false, "Tren - Distancia",
                [](const Edge& e) { return e.trainDist; });
}

template <typename T>
void Graph<T>::DijkstraTrainTime(T vertex, T dest) {
    runDijkstra(vertex, dest, dest != T(), true, "Tren - Tiempo",
                [](const Edge& e) { return e.trainTime; });
}

template <typename T>
void Graph<T>::DijkstraCarDist(T vertex, T dest) {
    runDijkstra(vertex, dest, dest != T(), false, "Carro - Distancia",
                [](const Edge& e) { return e.carDist; });
}

template <typename T>
void Graph<T>::DijkstraCarTime(T vertex, T dest) {
    auto tDist = runDijkstra(vertex, dest, dest != T(), false, "Tren - Distancia",
                             [](const Edge& e) { return e.trainDist; });
    auto tTime = runDijkstra(vertex, dest, dest != T(), true, "Tren - Tiempo",
                             [](const Edge& e) { return e.trainTime; });
    auto cDist = runDijkstra(vertex, dest, dest != T(), false, "Carro - Distancia",
                             [](const Edge& e) { return e.carDist; });
    auto cTime = runDijkstra(vertex, dest, dest != T(), true, "Carro - Tiempo",
                             [](const Edge& e) { return e.carTime; });

    if (dest != T()) {
        cout << "\nComparacion Tren vs Carro (" << vertex << " -> " << dest << "):" << endl;
        cout << "Tiempo: "
             << ((!tTime.reachable || !cTime.reachable || tTime.path != cTime.path || tTime.total != cTime.total)
                     ? "Diferente"
                     : "Igual")
             << endl;
        cout << "Distancia: "
             << ((!tDist.reachable || !cDist.reachable || tDist.path != cDist.path || tDist.total != cDist.total)
                     ? "Diferente"
                     : "Igual")
             << endl;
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

template <typename T>
void Graph<T>::generateAdjFile(const string& fileName) {
    // creamos un archivo con el nombre fileName
    ofstream file;

    // abrimos el archivo en modo escritura y truncado
    file.open(fileName, ofstream::out | fstream::trunc);

    // si el archivo se abrió correctamente, escribimos los logs en el archivo
    if (file.is_open()) {
        // iteramos desde inicio hasta fin
        for(int i = 0; i < adjList.size(); i++){
            cout << vertices[i] << " -> ";
            file << vertices[i] << " -> ";
            for(auto edge : adjList[i]) {
                // verificamos si el tren o el carro tienen datos vacíos
                bool trainEmpty = edge.trainTime <= 0 || edge.trainDist <= 0;
                bool carEmpty = edge.carTime <= 0 || edge.carDist <= 0;

                if (trainEmpty) {
                    cout << edge.target << " (tren - | carro " << edge.carTime << " " << edge.carDist << " km), ";
                    file << edge.target << " (tren - | carro " << edge.carTime << " " << edge.carDist << " km), ";
                } else if (carEmpty) {
                    cout << edge.target << " (tren " << edge.trainTime << " " << edge.trainDist << " km | carro -), ";
                    file << edge.target << " (tren " << edge.trainTime << " " << edge.trainDist << " km | carro -), ";
                } else {
                    cout << edge.target << " (tren " << edge.trainTime << " " << edge.trainDist << " km | carro " << edge.carTime << " " << edge.carDist << " km), ";
                    file << edge.target << " (tren " << edge.trainTime << " " << edge.trainDist << " km | carro " << edge.carTime << " " << edge.carDist << " km), ";
                }
            }
        }
    } else {
        // si el archivo no se abrió correctamente, imprimimos un mensaje de error
        cout << "Error al abrir el archivo" << endl;
    }

    // cerramos el archivo
    file.close();
}
#endif /* Graph_h */