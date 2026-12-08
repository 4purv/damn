#include <iostream>
using namespace std;

const int MAX_VERTICES = 100;

void displayMatrix(const int graph[][MAX_VERTICES], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << graph[i][j] << ' ';
        }
        cout << '\n';
    }
}

void bfs(const int graph[][MAX_VERTICES], int n, int start) {
    bool visited[MAX_VERTICES] = {};
    int queue[MAX_VERTICES];
    int front = 0;
    int rear = 0;

    visited[start] = true;
    queue[rear++] = start;

    while (front < rear) {
        int current = queue[front++];
        cout << current << ' ';

        for (int next = 0; next < n; next++) {
            if (graph[current][next] == 1 && !visited[next]) {
                visited[next] = true;
                queue[rear++] = next;
            }
        }
    }
}

void dfs(const int graph[][MAX_VERTICES], int n, int current,
         bool visited[]) {
    visited[current] = true;
    cout << current << ' ';

    for (int next = 0; next < n; next++) {
        if (graph[current][next] == 1 && !visited[next]) {
            dfs(graph, n, next, visited);
        }
    }
}

int main() {
    int graph[MAX_VERTICES][MAX_VERTICES] = {};
    int n, edges;

    cout << "Enter the number of vertices and edges: ";
    if (!(cin >> n >> edges) || n < 1 || n > MAX_VERTICES || edges < 0) {
        cout << "Invalid number of vertices or edges.\n";
        return 1;
    }

    cout << "Enter each edge as two vertex numbers (u v):\n";
    for (int i = 0; i < edges; i++) {
        int u, v;
        if (!(cin >> u >> v) || u < 0 || u >= n || v < 0 || v >= n) {
            cout << "Invalid edge.\n";
            return 1;
        }

        graph[u][v] = 1;
        graph[v][u] = 1;
    }

    cout << "\nAdjacency matrix\n";
    displayMatrix(graph, n);

    int start;
    cout << "\nEnter the starting vertex: ";
    if (!(cin >> start) || start < 0 || start >= n) {
        cout << "Invalid starting vertex.\n";
        return 1;
    }

    cout << "BFS: ";
    bfs(graph, n, start);

    bool visited[MAX_VERTICES] = {};
    cout << "\nDFS: ";
    dfs(graph, n, start, visited);
    cout << '\n';

    return 0;
}