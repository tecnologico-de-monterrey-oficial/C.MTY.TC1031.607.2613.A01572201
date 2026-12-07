#include "Encadenamiento.h"
#include "Graph.h"

/*using namespace std;
Edge defEdge(string source, string target, int weight, int trainTime, int carTime){
    Edge newEdge;
    newEdge.source = source;
    newEdge.target = target;
    newEdge.weight = weight;
    newEdge.trainTime = trainTime;
    newEdge.carTime = carTime;

    return newEdge;
}*/

int main(){
    // 1. Creacion del grafo
    Edge hold;
    Graph<string> grafo;
    grafo.addVertex("A");
    grafo.addVertex("B");
    grafo.addVertex("C");
    grafo.addVertex("D");
    grafo.addVertex("F");
    grafo.addVertex("G");
    grafo.addVertex("H");
    
    /*grafo.addEdge(defEdge("A", "B", 2, 5, 3));
    grafo.addEdge(defEdge("B", "C", 2, 5, 3));
    grafo.addEdge(defEdge("C", "D", 2, 5, 3));
    grafo.addEdge(defEdge("D", "F", 2, 5, 3));
    grafo.addEdge(defEdge("D", "G", 2, 5, 3));
    grafo.addEdge(defEdge("G", "H", 2, 5, 3));
    grafo.addEdge(defEdge("D", "H", 1, 5, 3));*/



    /*grafo.print();
    grafo.DFS("A");
    grafo.BFS("A");
    grafo.Dijkstra("A");*/


    // 2. Hashing
    Encadenamiento hash(10);

    hash.insert("A", 0);
    hash.insert("B", 1);
    hash.insert("C", 2);
    hash.insert("D", 3);
    hash.insert("E", 4);
    hash.insert("F", 5);
    hash.insert("G", 6);
    hash.insert("H", 7);

    hash.print();

    return 0;
}