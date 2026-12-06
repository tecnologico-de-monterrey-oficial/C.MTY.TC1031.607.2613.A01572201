// Daniel Gómez Guerrero
// A01572201

#ifndef GraphM_h
#define GraphM_h

#include <string>
#include <iostream>
#include <vector> 
#include <queue>
#include <stack>
#include <climits>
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

template <typename T>
void GraphM<T>::removeVertex(T vertex) {
    int index = findVertex(vertex);
    if (index != -1) {
        // Elimina el vértice del arreglo de vértices
        for (int i = index; i < size - 1; i++) {
            vertices[i] = vertices[i + 1];
        }
        // Elimina la fila y columna correspondiente en la matriz de adyacencia
        for (int i = index; i < size - 1; i++) {
            for (int j = 0; j < size; j++) {
                matrix[i][j] = matrix[i + 1][j];
            }
        }
        for (int j = index; j < size - 1; j++) {
            for (int i = 0; i < size; i++) {
                matrix[i][j] = matrix[i][j + 1];
            }
        }
        size--;
    } else {
        throw invalid_argument("El vertice no existe");
    }
}

template <typename T>
void GraphM<T>::removeEdge(T source, T target) {
    // Encuentra los índices de los vértices fuente y destino
    int sourceIndex = findVertex(source);
    int targetIndex = findVertex(target);
    // Si ambos vértices existen, elimina la arista estableciendo el peso a 0
    if (sourceIndex != -1 && targetIndex != -1) {
        matrix[sourceIndex][targetIndex] = 0;
    } else {
        throw invalid_argument("La fuente o el destino no existen");
    }
}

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

template <typename T>
void GraphM<T>::BFS(T vertex) {
    vector<bool> status(size, false);
    queue<int> q;
    int index = findVertex(vertex);
    if (index != -1) {
        q.push(index);
        status[index] = true;
        while (!q.empty()) {
            index = q.front();
            cout << vertices[index] << " ";
            q.pop();
            for (int j = 0; j < size; j++) {
                if (matrix[index][j] != 0 && !status[j]) {
                    q.push(j);
                    status[j] = true;
                }
            }
        }
        cout << endl;
    }
}

template <typename T>
void GraphM<T>::DFS(T vertex) {
    vector<bool> status(size, false);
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
                for (int j = 0; j < size; j++) {
                    if (matrix[index][j] != 0 && !status[j]) {
                        s.push(j);
                        status[j] = true;
                    }
                }
            }
        }
        cout << endl;
    }
}

template <typename T>
void GraphM<T>::Dijkstra(T vertex) {
    // Encuentra el índice del vértice inicial
    int index = findVertex(vertex);
    // Si el vértice no existe, lanza una excepción
    if (index == -1) {
        throw invalid_argument("El vertice no existe");
    }

    // Inicializa un vector de distancias con valores infinitos y establece la distancia del vértice inicial a 0
    vector<int> distances(size, INT_MAX);
    distances[index] = 0;

    // Crea una cola de prioridad para almacenar los vértices y sus distancias
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, index});

    // Mientras la cola de prioridad no esté vacía, continúa explorando
    while (!pq.empty()) {
        // Obtiene el vértice con la distancia más corta de la cola de prioridad
        int currentIndex = pq.top().second;
        // Obtiene la distancia actual del vértice
        int currentDistance = pq.top().first;
        pq.pop();

        // Si la distancia actual es mayor que la distancia almacenada, continúa con el siguiente vértice
        if (currentDistance > distances[currentIndex]) {
            continue;
        }

        // Explora los vecinos del vértice actual
        for (int neighborIndex = 0; neighborIndex < size; ++neighborIndex) {
            // Verifica si hay arista y obtiene el peso
            int weight = matrix[currentIndex][neighborIndex];

            if (weight != 0) { // Si hay arista
                int newDistance = currentDistance + weight;

                // Si la nueva distancia es menor que la distancia almacenada, actualiza la distancia y agrega el vecino a la cola de prioridad
                if (newDistance < distances[neighborIndex]) {
                    distances[neighborIndex] = newDistance;
                    pq.push({newDistance, neighborIndex});
                }
            }
        }
    }

    cout << "Distancias desde el vertice " << vertex << ":" << endl;
    // Imprime las distancias desde el vértice inicial a todos los demás vértices
    for (size_t i = 0; i < size; ++i) {
        cout << vertices[i] << ": ";
        if (distances[i] == INT_MAX) {
            cout << "infinito" << endl;
        } else {
            cout << distances[i] << endl;
        }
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