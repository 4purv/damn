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
Edge edges[2 * MAX_EDGES];
int edgeCount = 0;

void addEdge(int from, int to, int weight) {
    edges[edgeCount] = {to, weight, head[from]};
    head[from] = edgeCount;
    edgeCount++;
}

long long dijkstra(int vertices, int source, int destination) {
    long long distance[MAX_VERTICES];
    bool visited[MAX_VERTICES] = {};

    for (int v = 0; v < vertices; v++) {
        distance[v] = INF;
    }
    distance[source] = 0;

    for (int step = 0; step < vertices; step++) {
        int u = -1;

        // Select the unvisited vertex with the smallest distance.
        for (int v = 0; v < vertices; v++) {
            if (!visited[v] && (u == -1 || distance[v] < distance[u])) {
                u = v;
            }
        }

        if (u == -1 || distance[u] == INF) {
            break;
        }

        if (u == destination) {
            return distance[u];
        }

        visited[u] = true;

        // Check whether going through u gives a shorter route.
        for (int i = head[u]; i != -1; i = edges[i].next) {
            int v = edges[i].to;
            long long newDistance = distance[u] + edges[i].weight;

            if (!visited[v] && newDistance < distance[v]) {
                distance[v] = newDistance;
            }
        }
    }

    return -1;  // The destination is unreachable.
}

int main() {
    int vertices, inputEdges;

    cout << "Enter the number of vertices and edges: ";
    if (!(cin >> vertices >> inputEdges) ||
        vertices < 1 || vertices > MAX_VERTICES ||
        inputEdges < 0 || inputEdges > MAX_EDGES) {
        cout << "Invalid graph size.\n";
        return 1;
    }

    for (int v = 0; v < vertices; v++) {
        head[v] = -1;
    }

    cout << "Enter each edge as source, destination and weight:\n";
    for (int i = 0; i < inputEdges; i++) {
        int u, v, weight;
        if (!(cin >> u >> v >> weight) ||
            u < 0 || u >= vertices || v < 0 || v >= vertices ||
            weight < 0) {
            cout << "Invalid edge. Use valid vertices and nonnegative weights.\n";
            return 1;
        }

        addEdge(u, v, weight);
        addEdge(v, u, weight);
    }

    int source, destination;
    cout << "Enter source and destination vertices: ";
    if (!(cin >> source >> destination) ||
        source < 0 || source >= vertices ||
        destination < 0 || destination >= vertices) {
        cout << "Invalid source or destination.\n";
        return 1;
    }

    long long result = dijkstra(vertices, source, destination);

    if (result == -1) {
        cout << "The destination is unreachable from the source.\n";
    } else {
        cout << "Shortest distance from " << source << " to "
             << destination << ": " << result << '\n';
    }

    return 0;
}