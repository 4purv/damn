#include <iostream>
#include <algorithm>
using namespace std;

const int MAX_VERTICES = 100;
const int MAX_EDGES = 1000;

struct AdjNode {
    int to;
    int weight;
    int next;
};

struct Edge {
    int from;
    int to;
    int weight;
};

int head[MAX_VERTICES];
AdjNode adjacency[2 * MAX_EDGES];
int adjCount = 0;

int parent[MAX_VERTICES];
int componentSize[MAX_VERTICES];

void addEdge(int from, int to, int weight) {
    adjacency[adjCount] = {to, weight, head[from]};
    head[from] = adjCount;
    adjCount++;
}

int findRoot(int vertex) {
    if (parent[vertex] != vertex) {
        parent[vertex] = findRoot(parent[vertex]);
    }
    return parent[vertex];
}

bool unite(int u, int v) {
    int rootU = findRoot(u);
    int rootV = findRoot(v);

    if (rootU == rootV) {
        return false;  // Adding this edge would create a cycle.
    }

    // Attach the smaller component to the larger one.
    if (componentSize[rootU] < componentSize[rootV]) {
        swap(rootU, rootV);
    }

    parent[rootV] = rootU;
    componentSize[rootU] += componentSize[rootV];
    return true;
}

bool compareByWeight(const Edge& a, const Edge& b) {
    return a.weight < b.weight;
}

void kruskal(int vertices) {
    Edge edges[MAX_EDGES];
    int edgeCount = 0;

    for (int u = 0; u < vertices; u++) {
        parent[u] = u;
        componentSize[u] = 1;

        for (int i = head[u]; i != -1; i = adjacency[i].next) {
            int v = adjacency[i].to;

            // Collect each undirected edge once and skip self-loops.
            if (u < v) {
                edges[edgeCount++] = {u, v, adjacency[i].weight};
            }
        }
    }

    sort(edges, edges + edgeCount, compareByWeight);

    Edge mst[MAX_VERTICES - 1];
    int selected = 0;
    long long totalWeight = 0;

    for (int i = 0; i < edgeCount && selected < vertices - 1; i++) {
        Edge edge = edges[i];

        if (unite(edge.from, edge.to)) {
            mst[selected++] = edge;
            totalWeight += edge.weight;
        }
    }

    if (selected < vertices - 1) {
        cout << "The graph is disconnected. No spanning tree exists.\n";
        return;
    }

    cout << "\nEdges in the minimum spanning tree:\n";
    for (int i = 0; i < selected; i++) {
        cout << mst[i].from << " - " << mst[i].to
             << " (weight " << mst[i].weight << ")\n";
    }
    cout << "Total weight: " << totalWeight << '\n';
}

int main() {
    int vertices, edgeCount;

    cout << "Enter the number of vertices and edges: ";
    if (!(cin >> vertices >> edgeCount) ||
        vertices < 1 || vertices > MAX_VERTICES ||
        edgeCount < 0 || edgeCount > MAX_EDGES) {
        cout << "Invalid graph size.\n";
        return 1;
    }

    for (int u = 0; u < vertices; u++) {
        head[u] = -1;
    }

    cout << "Enter each edge as source, destination and weight:\n";
    for (int i = 0; i < edgeCount; i++) {
        int u, v, weight;

        if (!(cin >> u >> v >> weight) ||
            u < 0 || u >= vertices || v < 0 || v >= vertices) {
            cout << "Invalid edge.\n";
            return 1;
        }

        addEdge(u, v, weight);
        addEdge(v, u, weight);
    }

    kruskal(vertices);
    return 0;
}