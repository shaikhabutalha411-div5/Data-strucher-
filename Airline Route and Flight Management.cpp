
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

const int N = 5;

// BFS Traversal
void BFS(int s, vector<int> g[]) {
    bool visited[N] = {false};
    queue<int> q;

    visited[s] = true;
    q.push(s);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        cout << u << " ";

        for (int x : g[u]) {
            if (!visited[x]) {
                visited[x] = true;
                q.push(x);
            }
        }
    }
}

// DFS Traversal
void DFS(int u, vector<int> g[], bool visited[]) {
    visited[u] = true;
    cout << u << " ";

    for (int x : g[u]) {
        if (!visited[x]) {
            DFS(x, g, visited);
        }
    }
}

// Dijkstra's Algorithm
void Dijkstra(int w[N][N], int s, int d) {
    int dist[N], parent[N];
    bool used[N] = {false};

    for (int i = 0; i < N; i++) {
        dist[i] = INT_MAX;
        parent[i] = -1;
    }

    dist[s] = 0;

    for (int k = 0; k < N; k++) {
        int u = -1;

        for (int i = 0; i < N; i++) {
            if (!used[i] &&
                (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }

        if (u == -1 || dist[u] == INT_MAX)
            break;

        used[u] = true;

        for (int x = 0; x < N; x++) {
            if (w[u][x] > 0 && !used[x] &&
                dist[u] + w[u][x] < dist[x]) {

                dist[x] = dist[u] + w[u][x];
                parent[x] = u;
            }
        }
    }

    if (dist[d] == INT_MAX) {
        cout << "\nNo flight route available.\n";
    } else {
        cout << "\nShortest Flight Cost: " << dist[d];

        cout << "\nFlight Route: ";

        int path[N], count = 0;

        for (int x = d; x != -1; x = parent[x]) {
            path[count++] = x;
        }

        for (int i = count - 1; i >= 0; i--) {
            cout << path[i] << " ";
        }

        cout << endl;
    }
}

// Prim's Algorithm
void Prim(int w[N][N]) {
    int dist[N];
    bool used[N] = {false};

    for (int i = 0; i < N; i++) {
        dist[i] = INT_MAX;
    }

    dist[0] = 0;
    int total = 0;
    int count = 0;

    for (int k = 0; k < N; k++) {
        int u = -1;

        for (int i = 0; i < N; i++) {
            if (!used[i] &&
                (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }

        if (u == -1 || dist[u] == INT_MAX)
            break;

        used[u] = true;
        total += dist[u];
        count++;

        for (int x = 0; x < N; x++) {
            if (w[u][x] > 0 && !used[x] &&
                w[u][x] < dist[x]) {
                dist[x] = w[u][x];
            }
        }
    }

    if (count != N) {
        cout << "\nMinimum spanning network not possible.\n";
    } else {
        cout << "\nMinimum Flight Network Cost: "
             << total << endl;
    }
}

// Main Function
int main() {
    int w[N][N];

    cout << "Enter 5x5 Flight Cost Matrix:\n";
    cout << "(Enter 0 if there is no direct flight)\n";

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> w[i][j];
        }
    }

    vector<int> g[N];

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (w[i][j] > 0) {
                g[i].push_back(j);
            }
        }
    }

    int s, d;

    cout << "Enter Source Airport (0-4): ";
    cin >> s;

    cout << "Enter Destination Airport (0-4): ";
    cin >> d;

    if (s < 0 || s >= N || d < 0 || d >= N) {
        cout << "Invalid airport number!";
        return 0;
    }

    cout << "\nBFS Traversal: ";
    BFS(s, g);

    bool visited[N] = {false};

    cout << "\nDFS Traversal: ";
    DFS(s, g, visited);

    Dijkstra(w, s, d);

    Prim(w);

    return 0;
}
