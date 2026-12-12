#include <iostream>
#include <queue>
using namespace std;

const int V = 5;
const int INF = 1000000;

// adjacency matrix, 0 = no edge
int g[V][V] = {
//   A  B  C  D  E
    {0, 4, 1, 0, 0},   // A
    {4, 0, 2, 1, 0},   // B
    {1, 2, 0, 5, 0},   // C
    {0, 1, 5, 0, 3},   // D
    {0, 0, 0, 3, 0}    // E
};

char name(int i) { return 'A' + i; }

void BFS(int start)
{
    bool visited[V] = {false};
    queue<int> q;
    q.push(start);
    visited[start] = true;

    cout << "BFS: ";
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        cout << name(u) << " ";
        for (int v = 0; v < V; v++)
            if (g[u][v] && !visited[v])
            {
                visited[v] = true;
                q.push(v);
            }
    }
    cout << endl;
}

void DFS(int u, bool visited[])
{
    visited[u] = true;
    cout << name(u) << " ";
    for (int v = 0; v < V; v++)
        if (g[u][v] && !visited[v])
            DFS(v, visited);
}

// returns the unvisited vertex with the smallest value
int minVertex(int value[], bool done[])
{
    int best = -1;
    for (int i = 0; i < V; i++)
        if (!done[i] && (best == -1 || value[i] < value[best]))
            best = i;
    return best;
}

void dijkstra(int start)
{
    int dist[V];
    bool done[V] = {false};
    for (int i = 0; i < V; i++)
        dist[i] = INF;
    dist[start] = 0;

    for (int k = 0; k < V; k++)
    {
        int u = minVertex(dist, done);
        done[u] = true;
        for (int v = 0; v < V; v++)
            if (g[u][v] && dist[u] + g[u][v] < dist[v])
                dist[v] = dist[u] + g[u][v];
    }

    cout << "\nDijkstra (shortest distance from " << name(start) << "):" << endl;
    for (int i = 0; i < V; i++)
        cout << name(i) << " = " << dist[i] << endl;
}

// Minimum Spanning Tree
void prim()
{
    int key[V], parent[V];
    bool done[V] = {false};
    for (int i = 0; i < V; i++)
    {
        key[i] = INF;
        parent[i] = -1;
    }
    key[0] = 0;

    int total = 0;
    cout << "\nPrim (minimum spanning tree):" << endl;
    for (int k = 0; k < V; k++)
    {
        int u = minVertex(key, done);
        done[u] = true;
        total += key[u];
        if (parent[u] != -1)
            cout << name(parent[u]) << " - " << name(u) << " : " << key[u] << endl;
        for (int v = 0; v < V; v++)
            if (g[u][v] && !done[v] && g[u][v] < key[v])
            {
                key[v] = g[u][v];
                parent[v] = u;
            }
    }
    cout << "Total weight = " << total << endl;
}

int main()
{
    BFS(0);

    bool visited[V] = {false};
    cout << "DFS: ";
    DFS(0, visited);
    cout << endl;

    dijkstra(0);
    prim();
    return 0;
}
