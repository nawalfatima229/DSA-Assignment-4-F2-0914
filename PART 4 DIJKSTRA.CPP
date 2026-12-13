
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int V = 7;
const int MAX = 1000;
const double INF = 999999;

string places[V] = {
    "Civil Hospital Haripur",
    "Committee Chowk",
    "DHQ Hospital Haripur",
    "Harkishan Garh Fort",
    "Haripur Railway Station",
    "The University of Haripur",
    "Zafar Park"
};

double graph[V][V] = {0};

struct HeapNode {
    double distance;
    int vertex;
};

HeapNode heap[MAX];
int heapSize = 0;
int operationCount = 0;

// Smaller distance comes first.
// If distances are equal, smaller vertex comes first.
bool smaller(HeapNode a, HeapNode b) {
    if (a.distance != b.distance)
        return a.distance < b.distance;

    return a.vertex < b.vertex;
}

void showHeap(string operation) {
    if (operationCount < 5) {
        cout << "\nHeap after operation "
             << operationCount + 1
             << " (" << operation << "): ";

        for (int i = 0; i < heapSize; i++) {
            cout << "(" << heap[i].vertex
                 << ", " << heap[i].distance << ") ";
        }

        if (heapSize == 0)
            cout << "EMPTY";

        cout << endl;
    }

    operationCount++;
}

void insertHeap(double distance, int vertex) {
    if (heapSize >= MAX)
        return;

    HeapNode newNode;
    newNode.distance = distance;
    newNode.vertex = vertex;

    int i = heapSize;
    heap[heapSize++] = newNode;

    while (i > 0) {
        int parent = (i - 1) / 2;

        if (smaller(heap[parent], heap[i]))
            break;

        if (heap[parent].distance == heap[i].distance &&
            heap[parent].vertex == heap[i].vertex)
            break;

        HeapNode temp = heap[parent];
        heap[parent] = heap[i];
        heap[i] = temp;

        i = parent;
    }

    showHeap("INSERT");
}

HeapNode extractMin() {
    HeapNode result = heap[0];

    heap[0] = heap[heapSize - 1];
    heapSize--;

    int i = 0;

    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < heapSize &&
            smaller(heap[left], heap[smallest]))
            smallest = left;

        if (right < heapSize &&
            smaller(heap[right], heap[smallest]))
            smallest = right;

        if (smallest == i)
            break;

        HeapNode temp = heap[i];
        heap[i] = heap[smallest];
        heap[smallest] = temp;

        i = smallest;
    }

    showHeap("EXTRACT MIN");
    return result;
}

bool isEmpty() {
    return heapSize == 0;
}

void addRoad(int u, int v, double km) {
    graph[u][v] = km;
    graph[v][u] = km;
}

void dijkstra(int start, int destination) {
    double dist[V];
    int parent[V];
    bool visited[V] = {false};

    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    heapSize = 0;
    operationCount = 0;

    dist[start] = 0;
    insertHeap(0, start);

    while (!isEmpty()) {
        HeapNode current = extractMin();

        int u = current.vertex;

        // Ignore old heap entries.
        if (current.distance != dist[u])
            continue;

        if (visited[u])
            continue;

        visited[u] = true;

        for (int v = 0; v < V; v++) {
            if (graph[u][v] > 0 && !visited[v]) {
                double newDistance =
                    dist[u] + graph[u][v];

                if (newDistance < dist[v]) {
                    dist[v] = newDistance;
                    parent[v] = u;

                    // Lazy insertion into heap.
                    insertHeap(dist[v], v);
                }
            }
        }
    }

    cout << "\nSHORTEST DISTANCES FROM START\n";

    for (int i = 0; i < V; i++) {
        cout << places[i] << " : ";

        if (dist[i] == INF)
            cout << "Unreachable\n";
        else
            cout << fixed << setprecision(2)
                 << dist[i] << " km\n";
    }

    cout << "\nSHORTEST PATH TO DESTINATION\n";

    if (dist[destination] == INF) {
        cout << "No path found.\n";
        return;
    }

    int path[V];
    int count = 0;
    int current = destination;

    while (current != -1 && count < V) {
        path[count++] = current;
        current = parent[current];
    }

    for (int i = count - 1; i >= 0; i--) {
        cout << places[path[i]];

        if (i > 0)
            cout << " -> ";
    }

    cout << "\nTotal Distance: "
         << fixed << setprecision(2)
         << dist[destination] << " km\n";
}

int main() {
    cout << "====================================\n";
    cout << "       ASSIGNMENT 4 - PART 4\n";
    cout << "       DIJKSTRA'S ALGORITHM\n";
    cout << "       Name: NAWAL FATIMA\n";
    cout << "       Roll No: F24-0914\n";
    cout << "====================================\n";

    // Sample distances only.
    // Replace with actual Google Maps distances from Part 3.

    addRoad(0, 1, 0.5);
    addRoad(0, 2, 2.4);
    addRoad(0, 4, 1.1);
    addRoad(0, 6, 0.3);
    addRoad(1, 2, 2.7);
    addRoad(1, 3, 1.2);
    addRoad(1, 4, 0.8);
    addRoad(2, 3, 3.1);
    addRoad(2, 5, 7.5);
    addRoad(3, 4, 1.5);
    addRoad(4, 6, 1.3);
    addRoad(5, 6, 5.8);

    cout << "\nStart Vertex: 0";
    cout << "\nDestination Vertex: 3\n";

    dijkstra(0, 3);

    cout << "\n====================================\n";
    cout << "          PROGRAM COMPLETED\n";
    cout << "====================================\n";

    return 0;
}
