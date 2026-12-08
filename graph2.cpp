#include <iostream>
using namespace std;

const int MAX_VERTICES = 100;
const int MAX_EDGES = 1000;
const long long INF = 1LL << 60;

struct Edge {
    int to;
    int weight;
    int next;  // Index of the next edge in this adjacency list.
};

int head[MAX_VERTICES];
Edge edges[2 * MAX_EDGES];  // Store each undirected edge in both directions.
int edgeCount = 0;

void addEdge(int from, int to, int weight) {
    edges[edgeCount] = {to, weight, head[from]};
    head[from] = edgeCount;
    edgeCount++;
}

void prim(int vertices) {
    long long key[MAX_VERTICES];
    int parent[MAX_VERTICES];
    bool inMST[MAX_VERTICES] = {};

    for (int v = 0; v < vertices; v++) {
        key[v] = INF;
        parent[v] = -1;
    }

    key[0] = 0;

    for (int step = 0; step < vertices; step++) {
        int u = -1;

        // Pick the vertex with the cheapest connection to the tree.
        for (int v = 0; v < vertices; v++) {
            if (!inMST[v] && (u == -1 || key[v] < key[u])) {
                u = v;
            }
        }

        if (u == -1 || key[u] == INF) {
            cout << "The graph is disconnected. No spanning tree exists.\n";
            return;
        }

        inMST[u] = true;

        // Check only the neighbors in u's adjacency list.
        for (int i = head[u]; i != -1; i = edges[i].next) {
            int v = edges[i].to;
            int weight = edges[i].weight;

            if (!inMST[v] && weight < key[v]) {
                key[v] = weight;
                parent[v] = u;
            }
        }
    }

    long long totalWeight = 0;
    cout << "\nEdges in the minimum spanning tree:\n";
    cout << "Edge\tWeight\n";

    for (int v = 1; v < vertices; v++) {
        cout << parent[v] << " - " << v << '\t' << key[v] << '\n';
        totalWeight += key[v];
    }

    cout << "Total weight: " << totalWeight << '\n';
}

int main() {
    int vertices, edgeInputCount;

    cout << "Enter the number of vertices and edges: ";
    if (!(cin >> vertices >> edgeInputCount) ||
        vertices < 1 || vertices > MAX_VERTICES ||
        edgeInputCount < 0 || edgeInputCount > MAX_EDGES) {
        cout << "Invalid graph size.\n";
        return 1;
    }

    for (int v = 0; v < vertices; v++) {
        head[v] = -1;
    }

    cout << "Enter each edge as source, destination and weight:\n";
    for (int i = 0; i < edgeInputCount; i++) {
        int u, v, weight;
        if (!(cin >> u >> v >> weight) ||
            u < 0 || u >= vertices || v < 0 || v >= vertices) {
            cout << "Invalid edge.\n";
            return 1;
        }

        addEdge(u, v, weight);
        addEdge(v, u, weight);
    }

    prim(vertices);
    return 0;
}