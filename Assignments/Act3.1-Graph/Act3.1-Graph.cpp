// Daniel Gómez Guerrero
// A01572201

#include "GraphM.h"
#include "Graph.h"

int main() {
    int option = -1;
    GraphM<string> graphM;
    Graph<string> graph;

    while (option != 17) {
        cout << "\nQue accion desea realizar?" << endl;
        cout << "1. Agregar vertice a matriz de adyacencias." << endl;
        cout << "2. Agregar arista a matriz de adyacencias." << endl;
        cout << "3. Eliminar vertice de matriz de adyacencias." << endl;
        cout << "4. Eliminar arista de matriz de adyacencias." << endl;
        cout << "5. Imprimir matriz de adyacencias." << endl;
        cout << "6. Usar BFS en matriz de adyacencias." << endl;
        cout << "7. Usar DFS en matriz de adyacencias." << endl;
        cout << "8. Usar Dijkstra en matriz de adyacencias." << endl;
        cout << "9. Agregar vertice a lista de adyacencias." << endl;
        cout << "10. Agregar arista a lista de adyacencias." << endl;
        cout << "11. Eliminar vertice de lista de adyacencias." << endl;
        cout << "12. Eliminar arista de lista de adyacencias." << endl;
        cout << "13. Imprimir lista de adyacencias." << endl;
        cout << "14. Usar BFS en lista de adyacencias." << endl;
        cout << "15. Usar DFS en lista de adyacencias." << endl;
        cout << "16. Usar Dijkstra en lista de adyacencias." << endl;
        cout << "17. Salir." << endl;
        cin >> option;
        cin.ignore();

        switch (option) {
            case 1: {
                string vertex;
                cout << "Ingrese el vertice a agregar a la matriz de adyacencias: ";
                cin >> vertex;
                graphM.addVertex(vertex);
                cout << "Vertice agregado a la matriz de adyacencias." << endl;
                break;
            }

            case 2: {
                string source, target;
                int weight;
                cout << "Ingrese el vertice fuente: ";
                cin >> source;
                cout << "Ingrese el vertice destino: ";
                cin >> target;
                cout << "Ingrese el peso de la arista: ";
                cin >> weight;
                graphM.addEdge(source, target, weight);
                cout << "Arista agregada a la matriz de adyacencias." << endl;
                break;
            }

            case 3: {
                string vertex;
                cout << "Ingrese el vertice a eliminar de la matriz de adyacencias: ";
                cin >> vertex;
                graphM.removeVertex(vertex);
                cout << "Vertice eliminado de la matriz de adyacencias." << endl;
                break;
            }

            case 4: {
                string source, target;
                cout << "Ingrese el vertice fuente: ";
                cin >> source;
                cout << "Ingrese el vertice destino: ";
                cin >> target;
                graphM.removeEdge(source, target);
                cout << "Arista eliminada de la matriz de adyacencias." << endl;
                break;
            }

            case 5: {
                graphM.print();
                break;
            }

            case 6: {
                string vertex;
                cout << "Ingrese el vertice inicial para BFS en matriz de adyacencias: ";
                cin >> vertex;
                graphM.BFS(vertex);
                break;
            }

            case 7: {
                string vertex;
                cout << "Ingrese el vertice inicial para DFS en matriz de adyacencias: ";
                cin >> vertex;
                graphM.DFS(vertex);
                break;
            }

            case 8: {
                string vertex;
                cout << "Ingrese el vertice inicial para Dijkstra en matriz de adyacencias: ";
                cin >> vertex;
                graphM.Dijkstra(vertex);
                break;
            }

            case 9: {
                string vertex;
                cout << "Ingrese el vertice a agregar a la lista de adyacencias: ";
                cin >> vertex;
                graph.addVertex(vertex);
                cout << "Vertice agregado a la lista de adyacencias." << endl;
                break;
            }

            case 10: {
                string source, target;
                int weight;
                cout << "Ingrese el vertice fuente: ";
                cin >> source;
                cout << "Ingrese el vertice destino: ";
                cin >> target;
                cout << "Ingrese el peso de la arista: ";
                cin >> weight;
                Edge edge(source, target, weight);
                graph.addEdge(edge);
                cout << "Arista agregada a la lista de adyacencias." << endl;
                break;
            }

            case 11: {
                string vertex;
                cout << "Ingrese el vertice a eliminar de la lista de adyacencias: ";
                cin >> vertex;
                graph.removeVertex(vertex);
                cout << "Vertice eliminado de la lista de adyacencias." << endl;
                break;
            }

            case 12: {
                string source, target;
                cout << "Ingrese el vertice fuente: ";
                cin >> source;
                cout << "Ingrese el vertice destino: ";
                cin >> target;
                Edge edge(source, target, 0); // El peso no importa para eliminar
                graph.removeEdge(edge);
                cout << "Arista eliminada de la lista de adyacencias." << endl;
                break;
            }

            case 13: {
                graph.print();
                break;
            }

            case 14: {
                string vertex;
                cout << "Ingrese el vertice inicial para BFS en lista de adyacencias: ";
                cin >> vertex;
                graph.BFS(vertex);
                break;
            }
            
            case 15: {
                string vertex;
                cout << "Ingrese el vertice inicial para DFS en lista de adyacencias: ";
                cin >> vertex;
                graph.DFS(vertex);
                break;
            }

            case 16: {
                string vertex;
                cout << "Ingrese el vertice inicial para Dijkstra en lista de adyacencias: ";
                cin >> vertex;
                graph.Dijkstra(vertex);
                break;
            }

            case 17:
                // salimos del programa
                cout << "Saliendo del programa..." << endl;
                return 0;

            default: 
                cout << "Opcion no valida. Intente de nuevo." << endl;
                option = -1; // reiniciamos la opción para que el ciclo continue
                break;
        }
    }
}