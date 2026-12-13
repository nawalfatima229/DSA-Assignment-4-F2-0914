
#include <iostream>
#include <string>
using namespace std;

const int V = 7;

string places[V] = {
    "Civil Hospital Haripur",
    "Committee Chowk",
    "DHQ Hospital Haripur",
    "Harkishan Garh Fort",
    "Haripur Railway Station",
    "The University of Haripur",
    "Zafar Park"
};

struct Node {
    int vertex;
    double distance;
    Node* next;
};

Node* adj[V] = {NULL};

bool visited[V];

// Insert neighbors in ascending vertex order.
// Vertex numbers are arranged alphabetically by place name.
void addOneWay(int u, int v, double w) {
    Node* newNode = new Node;
    newNode->vertex = v;
    newNode->distance = w;
    newNode->next = NULL;

    if (adj[u] == NULL || adj[u]->vertex > v) {
        newNode->next = adj[u];
        adj[u] = newNode;
        return;
    }

    Node* current = adj[u];

    while (current->next != NULL &&
           current->next->vertex < v) {
        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;
}

void addRoad(int u, int v, double km) {
    addOneWay(u, v, km);
    addOneWay(v, u, km);
}

void displayGraph() {
    cout << "\nADJACENCY LIST\n";

    for (int i = 0; i < V; i++) {
        cout << i << " (" << places[i] << ") -> ";

        Node* temp = adj[i];

        while (temp != NULL) {
            cout << temp->vertex << " ("
                 << places[temp->vertex] << ", "
                 << temp->distance << " km) -> ";

            temp = temp->next;
        }

        cout << "NULL\n";
    }
}

void BFS(int start) {
    for (int i = 0; i < V; i++)
        visited[i] = false;

    int queue[V];
    int front = 0, rear = 0;

    visited[start] = true;
    queue[rear++] = start;

    cout << "\nBFS Traversal: ";

    while (front < rear) {
        int current = queue[front++];

        cout << places[current] << " -> ";

        Node* temp = adj[current];

        while (temp != NULL) {
            int nextVertex = temp->vertex;

            if (!visited[nextVertex]) {
                visited[nextVertex] = true;
                queue[rear++] = nextVertex;
            }

            temp = temp->next;
        }
    }

    cout << "END\n";
}

void DFS(int current) {
    visited[current] = true;

    cout << places[current] << " -> ";

    Node* temp = adj[current];

    while (temp != NULL) {
        int nextVertex = temp->vertex;

        if (!visited[nextVertex]) {
            DFS(nextVertex);
        }

        temp = temp->next;
    }
}

int main() {
    cout << "====================================\n";
    cout << "       ASSIGNMENT 4 - PART 3\n";
    cout << "       GRAPH (BFS AND DFS)\n";
    cout << "       Name: NAWAL FATIMA\n";
    cout << "       Roll No: F24-0914\n";
    cout << "====================================\n";

    // Sample road distances in kilometers.
    // Replace these with your Google Maps distances.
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

    cout << "\nTotal Vertices: " << V;
    cout << "\nStart Vertex: 0";
    cout << "\nDestination Vertex: 3\n";

    displayGraph();

    BFS(0);

    for (int i = 0; i < V; i++)
        visited[i] = false;

    cout << "\nDFS Traversal: ";
    DFS(0);
    cout << "END\n";

    cout << "\n====================================\n";
    cout << "          PROGRAM COMPLETED\n";
    cout << "====================================\n";

    return 0;
}
