
#include <iostream>
#include <string>
using namespace std;

const int V = 6;

string courses[V] = {
    "Programming Fundamentals",
    "Calculus",
    "Object Oriented Programming",
    "Discrete Mathematics",
    "Data Structures",
    "Algorithms"
};

int graph[V][V] = {0};

void addEdge(int u, int v) {
    graph[u][v] = 1;
}

void topologicalSort() {
    int indegree[V] = {0};
    int queue[V];
    int front = 0, rear = 0;
    int processed = 0;

    // Calculate incoming edges.
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (graph[i][j] == 1) {
                indegree[j]++;
            }
        }
    }

    // Add vertices with zero indegree.
    for (int i = 0; i < V; i++) {
        if (indegree[i] == 0) {
            queue[rear++] = i;
        }
    }

    cout << "\nTopological Order: ";

    while (front < rear) {
        int u = queue[front++];

        cout << courses[u] << " -> ";
        processed++;

        for (int v = 0; v < V; v++) {
            if (graph[u][v] == 1) {
                indegree[v]--;

                if (indegree[v] == 0) {
                    queue[rear++] = v;
                }
            }
        }
    }

    cout << "END\n";

    cout << "Processed Vertices: "
         << processed << " / " << V << endl;

    if (processed == V) {
        cout << "Result: No cycle detected. Graph is a DAG.\n";
    } else {
        cout << "Result: Cycle detected in the graph!\n";
    }
}

int main() {
    cout << "====================================\n";
    cout << "       ASSIGNMENT 4 - PART 5\n";
    cout << "       TOPOLOGICAL SORTING\n";
    cout << "       Name: NAWAL FATIMA\n";
    cout << "       Roll No: F24-0914\n";
    cout << "====================================\n";

    // Create the directed acyclic graph.
    addEdge(0, 2);
    addEdge(0, 3);
    addEdge(0, 5);
    addEdge(1, 3);
    addEdge(1, 4);
    addEdge(2, 4);
    addEdge(3, 4);
    addEdge(3, 5);

    cout << "\nINITIAL GRAPH (DAG)\n";
    topologicalSort();

    // Add reverse of existing edge 0 -> 5.
    // This creates a cycle: 0 -> 5 -> 0.
    cout << "\nADDING REVERSE EDGE: 5 -> 0\n";
    addEdge(5, 0);

    cout << "\nGRAPH AFTER ADDING REVERSE EDGE\n";
    topologicalSort();

    cout << "\n====================================\n";
    cout << "          PROGRAM COMPLETED\n";
    cout << "====================================\n";

    return 0;
}
