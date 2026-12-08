
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

const int N = 5;

// Depth First Search
void dfs(int u, vector<int> g[], bool vis[]) {
    vis[u] = true;
    cout << u << " ";

    for (int v : g[u]) {
        if (!vis[v]) {
            dfs(v, g, vis);
        }
    }
}

// Breadth First Search
void bfs(int s, vector<int> g[]) {
    bool vis[N] = {};
    queue<int> q;

    vis[s] = true;
    q.push(s);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        cout << u << " ";

        for (int v : g[u]) {
            if (!vis[v]) {
                vis[v] = true;
                q.push(v);
            }
        }
    }
}

int main() {
    int w[N][N];

    cout << "Enter 5x5 road cost matrix (0 = no road):\n";

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> w[i][j];

            if (w[i][j] < 0) {
                cout << "Road costs cannot be negative.\n";
                return 0;
            }
        }
    }

    vector<int> g[N];

    // Create graph
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (w[i][j] > 0) {
                g[i].push_back(j);
            }
        }
    }

    int s, d;

    cout << "Enter start and destination (0-4): ";
    cin >> s >> d;

    if (s < 0 || s >= N || d < 0 || d >= N) {
        cout << "Invalid location!\n";
        return 0;
    }

    // BFS
    cout << "\nBFS: ";
    bfs(s, g);

    // DFS
    bool vis[N] = {};

    cout << "\nDFS: ";
    dfs(s, g, vis);

    // Dijkstra's Shortest Path
    int dist[N], used[N] = {}, parent[N];

    for (int i = 0; i < N; i++) {
        dist[i] = INT_MAX;
        parent[i] = -1;
    }

    dist[s] = 0;

    for (int k = 0; k < N; k++) {
        int u = -1;

        for (int i = 0; i < N; i++) {
            if (!used[i] && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }

        if (u == -1 || dist[u] == INT_MAX) {
            break;
        }

        used[u] = true;

        for (int v = 0; v < N; v++) {
            if (w[u][v] > 0 && dist[u] + w[u][v] < dist[v]) {
                dist[v] = dist[u] + w[u][v];
                parent[v] = u;
            }
        }
    }

    // Display shortest path
    if (dist[d] == INT_MAX) {
        cout << "\nNo route available.";
    }
    else {
        cout << "\nShortest cost: " << dist[d];
        cout << "\nShortest path: ";

        int path[N], len = 0;

        for (int x = d; x != -1; x = parent[x]) {
            path[len++] = x;
        }

        for (int i = len - 1; i >= 0; i--) {
            cout << path[i] << " ";
        }
    }

    // Prim's Minimum Spanning Tree
    for (int i = 0; i < N; i++) {
        used[i] = false;
        dist[i] = INT_MAX;
    }

    dist[0] = 0;
    int total = 0;
    int count = 0;

    for (int k = 0; k < N; k++) {
        int u = -1;

        for (int i = 0; i < N; i++) {
            if (!used[i] && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }

        if (u == -1 || dist[u] == INT_MAX) {
            break;
        }

        used[u] = true;
        total += dist[u];
        count++;

        for (int v = 0; v < N; v++) {
            if (w[u][v] > 0 && !used[v] && w[u][v] < dist[v]) {
                dist[v] = w[u][v];
            }
        }
    }

    if (count == N) {
        cout << "\nMinimum Spanning Tree Cost (Prim): " << total;
    }
    else {
        cout << "\nMinimum Spanning Tree does not exist.";
    }

    cout << "\n";
    return 0;
}
