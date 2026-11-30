#include "BST.h"
#include "Heap.h"

int main() {
    BST<int> bst;
    cout << "BST" << endl;
    bst.insert(40);
    bst.insert(87);
    bst.insert(56);
    bst.insert(23);
    bst.insert(5);
    bst.insert(113);
    bst.insert(2);
    bst.insert(45);
    bst.insert(67);
    bst.insert(68);
    bst.insert(90);
    bst.print();

    if (bst.find(40)) {
        cout << "si se encuentra el nodo" << endl;
    } else {
        cout << "no se encuentra el nodo" << endl;
    }

    bst.visit("preOrder");
    bst.visit("inOrder");
    bst.visit("postOrder");
    /*bst.remove(40);
    bst.print();
    bst.remove(2);
    bst.print();*/
    bst.remove(68);
    bst.print();
    cout << "Height: " << bst.height() << endl;

    cout << "\nHeap" << endl;

    /*Heap<int> heap;
    heap.push(1);
    heap.push(57);
    heap.push(5);
    heap.push(34);
    heap.push(19);
    heap.push(29);*/

    vector<int> list = {29, 45, 67, 23, 89, 100, 35};
    Heap<int> heap(list);
    heap.print();
    heap.printTree(0, 0);
    cout << "Height: " << heap.height() << endl;

    heap.pop();
    heap.print();
    cout << heap.top();


    return 0;
}