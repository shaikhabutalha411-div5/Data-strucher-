
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

const int N = 5;

// BFS Traversal
void BFS(int start, vector<int> graph[]) {
    bool visited[N] = {false};
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        cout << u << " ";

        for (int v : graph[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
}

// DFS Traversal
void DFS(int u, vector<int> graph[], bool visited[]) {
    visited[u] = true;
    cout << u << " ";

    for (int v : graph[u]) {
        if (!visited[v]) {
            DFS(v, graph, visited);
        }
    }
}

// Dijkstra's Algorithm
void Dijkstra(int cost[N][N], int start, int destination) {
    int dist[N];
    bool visited[N] = {false};
    int parent[N];

    for (int i = 0; i < N; i++) {
        dist[i] = INT_MAX;
        parent[i] = -1;
    }

    dist[start] = 0;

    for (int i = 0; i < N; i++) {
        int u = -1;

        for (int j = 0; j < N; j++) {
            if (!visited[j] &&
                (u == -1 || dist[j] < dist[u])) {
                u = j;
            }
        }

        if (u == -1 || dist[u] == INT_MAX)
            break;

        visited[u] = true;

        for (int v = 0; v < N; v++) {
            if (cost[u][v] > 0 &&
                !visited[v] &&
                dist[u] + cost[u][v] < dist[v]) {

                dist[v] = dist[u] + cost[u][v];
                parent[v] = u;
            }
        }
    }

    if (dist[destination] == INT_MAX) {
        cout << "\nNo delivery route available.\n";
    } else {
        cout << "\nShortest Delivery Cost: "
             << dist[destination] << endl;

        cout << "Shortest Route: ";

        int path[N];
        int count = 0;

        for (int v = destination; v != -1; v = parent[v]) {
            path[count++] = v;
        }

        for (int i = count - 1; i >= 0; i--) {
            cout << path[i] << " ";
        }

        cout << endl;
    }
}

// Find function for Kruskal
int findParent(int parent[], int x) {
    if (parent[x] != x) {
        parent[x] = findParent(parent, parent[x]);
    }
    return parent[x];
}

// Kruskal's Algorithm
void Kruskal(int cost[N][N]) {
    struct Edge {
        int u, v, weight;
    };

    vector<Edge> edges;

    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            if (cost[i][j] > 0) {
                edges.push_back({i, j, cost[i][j]});
            }
        }
    }

    sort(edges.begin(), edges.end(),
         [](Edge a, Edge b) {
             return a.weight < b.weight;
         });

    int parent[N];

    for (int i = 0; i < N; i++) {
        parent[i] = i;
    }

    int totalCost = 0;
    int count = 0;

    cout << "\nMinimum Spanning Tree Edges:\n";

    for (Edge e : edges) {
        int a = findParent(parent, e.u);
        int b = findParent(parent, e.v);

        if (a != b) {
            parent[a] = b;

            cout << e.u << " - " << e.v
                 << " : " << e.weight << endl;

            totalCost += e.weight;
            count++;
        }

        if (count == N - 1)
            break;
    }

    if (count != N - 1) {
        cout << "Graph is disconnected. MST is not possible.\n";
    } else {
        cout << "Minimum Network Cost: " << totalCost << endl;
    }
}

// Main Function
int main() {
    int cost[N][N];

    cout << "Enter 5x5 Delivery Cost Matrix:\n";
    cout << "(Enter 0 if there is no direct road)\n";

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> cost[i][j];
        }
    }

    vector<int> graph[N];

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (cost[i][j] > 0) {
                graph[i].push_back(j);
            }
        }
    }

    int start, destination;

    cout << "\nEnter Warehouse Location (0-4): ";
    cin >> start;

    cout << "Enter Delivery Center (0-4): ";
    cin >> destination;

    if (start < 0 || start >= N ||
        destination < 0 || destination >= N) {
        cout << "Invalid location!";
        return 0;
    }

    cout << "\nBFS Traversal: ";
    BFS(start, graph);

    bool visited[N] = {false};

    cout << "\nDFS Traversal: ";
    DFS(start, graph, visited);

    cout << "\n";

    Dijkstra(cost, start, destination);

    Kruskal(cost);

    return 0;
}
