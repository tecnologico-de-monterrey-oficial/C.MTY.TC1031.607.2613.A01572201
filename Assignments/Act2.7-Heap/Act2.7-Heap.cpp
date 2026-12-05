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
        cout << "7. Verificar si está vacío el MaxHeap." << endl;
        cout << "8. Verificar si está vacío el MinHeap." << endl;
        cout << "9. Obtener el tamaño del MaxHeap." << endl;
        cout << "10. Obtener el tamaño del MinHeap." << endl;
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
                    cout << "El MaxHeap está vacío." << endl;
                }
                break;
            }

            case 4: {
                if (!minHeap.empty()) {
                    int topValue = minHeap.pop();
                    cout << "Tope eliminado del MinHeap: " << topValue << endl;
                } else {
                    cout << "El MinHeap está vacío." << endl;
                }
                break;
            }

            case 5: {
                if (!maxHeap.empty()) {
                    int topValue = maxHeap.top();
                    cout << "Tope del MaxHeap: " << topValue << endl;
                } else {
                    cout << "El MaxHeap está vacío." << endl;
                }
                break;
            }

            case 6: {
                if (!minHeap.empty()) {
                    int topValue = minHeap.top();
                    cout << "Tope del MinHeap: " << topValue << endl;
                } else {
                    cout << "El MinHeap está vacío." << endl;
                }
                break;
            }

            case 7: {
                if (maxHeap.empty()) {
                    cout << "El MaxHeap está vacío." << endl;
                } else {
                    cout << "El MaxHeap NO está vacío." << endl;
                }
                break;
            }

            case 8: {
                if (minHeap.empty()) {
                    cout << "El MinHeap está vacío." << endl;
                } else {
                    cout << "El MinHeap NO está vacío." << endl;
                }
                break;
            }

            case 9: {
                size_t size = maxHeap.size();
                cout << "Tamaño del MaxHeap: " << size << endl;
                break;
            }

            case 10: {
                size_t size = minHeap.size();
                cout << "Tamaño del MinHeap: " << size << endl;
                break;
            }

            case 11: {
                vector<int> list;
                int n, value;
                cout << "Ingrese la cantidad de elementos para heapSort con MaxHeap: ";
                cin >> n;
                cout << "Ingrese los elementos:" << endl;
                for (int i = 0; i < n; ++i) {
                    cin >> value;
                    list.push_back(value);
                }
                vector<int> sorted = maxHeap.heapSort(list);
                cout << "Elementos ordenados (heapSort con MaxHeap): ";
                for (const auto& val : sorted) {
                    cout << val << " ";
                }
                cout << endl;
                break;
            }

            case 12: {
                vector<int> list;
                int n, value;
                cout << "Ingrese la cantidad de elementos para heapSort con MinHeap: ";
                cin >> n;
                cout << "Ingrese los elementos:" << endl;
                for (int i = 0; i < n; ++i) {
                    cin >> value;
                    list.push_back(value);
                }
                vector<int> sorted = minHeap.heapSort(list);
                cout << "Elementos ordenados (heapSort con MinHeap): ";
                for (const auto& val : sorted) {
                    cout << val << " ";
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
