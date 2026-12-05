// Daniel Gómez Guerrero
// A01572201

#include "Heap.h"
#include "MinHeap.h"

int main() {
    int option = -1;
    Heap<int> maxHeap;
    MinHeap<int> minHeap;

    while (option != 13) {
        cout << "\nQue accion desea realizar?" << endl;
        cout << "1. Insertar valores al MaxHeap." << endl;
        cout << "2. Insertar valores al MinHeap." << endl;
        cout << "3. Eliminar el tope del MaxHeap." << endl;
        cout << "4. Eliminar el tope del MinHeap." << endl;
        cout << "5. Consultar el tope del MaxHeap." << endl;
        cout << "6. Consultar el tope del MinHeap." << endl;
        cout << "7. Verificar si esta vacio el MaxHeap." << endl;
        cout << "8. Verificar si esta vacio el MinHeap." << endl;
        cout << "9. Obtener el tamano del MaxHeap." << endl;
        cout << "10. Obtener el tamano del MinHeap." << endl;
        cout << "11. heapSort con MaxHeap." << endl;
        cout << "12. heapSort con MinHeap." << endl;
        cout << "13. Salir." << endl;
        cin >> option;
        cin.ignore();

        switch (option) {
            case 1: {
                int value;
                cout << "Ingrese un valor para insertar en el MaxHeap: ";
                cin >> value;
                maxHeap.push(value);
                cout << "Valor insertado en el MaxHeap." << endl;
                break;
            }

            case 2: {
                int value;
                cout << "Ingrese un valor para insertar en el MinHeap: ";
                cin >> value;
                minHeap.push(value);
                cout << "Valor insertado en el MinHeap." << endl;
                break;
            }

           case 3: {
                if (!maxHeap.empty()) {
                    int topValue = maxHeap.pop();
                    cout << "Tope eliminado del MaxHeap: " << topValue << endl;
                } else {
                    cout << "El MaxHeap esta vacio." << endl;
                }
                break;
            }

            case 4: {
                if (!minHeap.empty()) {
                    int topValue = minHeap.pop();
                    cout << "Tope eliminado del MinHeap: " << topValue << endl;
                } else {
                    cout << "El MinHeap esta vacio." << endl;
                }
                break;
            }

            case 5: {
                if (!maxHeap.empty()) {
                    int topValue = maxHeap.top();
                    cout << "Tope del MaxHeap: " << topValue << endl;
                } else {
                    cout << "El MaxHeap esta vacio." << endl;
                }
                break;
            }

            case 6: {
                if (!minHeap.empty()) {
                    int topValue = minHeap.top();
                    cout << "Tope del MinHeap: " << topValue << endl;
                } else {
                    cout << "El MinHeap esta vacio." << endl;
                }
                break;
            }

            case 7: {
                if (maxHeap.empty()) {
                    cout << "El MaxHeap esta vacio." << endl;
                } else {
                    cout << "El MaxHeap NO esta vacio." << endl;
                }
                break;
            }

            case 8: {
                if (minHeap.empty()) {
                    cout << "El MinHeap esta vacio." << endl;
                } else {
                    cout << "El MinHeap NO esta vacio." << endl;
                }
                break;
            }

            case 9: {
                size_t size = maxHeap.size();
                cout << "Tamano del MaxHeap: " << size << endl;
                break;
            }

            case 10: {
                size_t size = minHeap.size();
                cout << "Tamano del MinHeap: " << size << endl;
                break;
            }

            case 11: {
                // creamos un vector para almacenar los elementos ordenados
                vector<int> sorted;
                while (!maxHeap.empty()) {
                    sorted.push_back(maxHeap.pop());
                }
                cout << "Elementos ordenados (heapSort con MaxHeap): ";
                // iteramos desde el final del vector hasta el inicio para mostrar en orden descendente
                for (int i = sorted.size() - 1; i >= 0; --i) {
                    cout << sorted[i] << " ";
                }
                cout << endl;
                break;
            }

            case 12: {
                // creamos un vector para almacenar los elementos ordenados
                vector<int> sorted;
                while (!minHeap.empty()) {
                    sorted.push_back(minHeap.pop());
                }
                cout << "Elementos ordenados (heapSort con MinHeap): ";
                // iteramos desde el inicio del vector hasta el final para mostrar en orden ascendente
                for (int i = 0; i < sorted.size(); ++i) {
                    cout << sorted[i] << " ";
                }
                cout << endl;
                break;
            }

            case 13:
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
