// Parallel BFS and DFS using OpenMP
// Dynamic edge input from user

#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

using namespace std;

class Graph {
    int V;
    vector<vector<int>> adj;

public:
    Graph(int v) {
        V = v;
        adj.resize(V);
    }

    // Add edge
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u); // Undirected graph
    }

    // Parallel BFS
    void BFS(int start) {

        vector<int> visited(V, 0);
        queue<int> q;

        visited[start] = 1;
        q.push(start);

        cout << "\nParallel BFS: ";

        while (!q.empty()) {

            int node = q.front();
            q.pop();

            cout << node << " ";

            #pragma omp parallel for
            for (int i = 0; i < adj[node].size(); i++) {

                int next = adj[node][i];

                if (!visited[next]) {

                    #pragma omp critical
                    {
                        if (!visited[next]) {
                            visited[next] = 1;
                            q.push(next);
                        }
                    }
                }
            }
        }
    }

    // DFS Utility
    void DFSUtil(int node, vector<int>& visited) {

        visited[node] = 1;

        #pragma omp critical
        cout << node << " ";

        #pragma omp parallel for
        for (int i = 0; i < adj[node].size(); i++) {

            int next = adj[node][i];

            if (!visited[next]) {
                DFSUtil(next, visited);
            }
        }
    }

    // Parallel DFS
    void DFS(int start) {

        vector<int> visited(V, 0);

        cout << "\nParallel DFS: ";

        DFSUtil(start, visited);
    }
};

int main() {

    int V, E;

    cout << "Enter number of vertices: ";
    cin >> V;

    cout << "Enter number of edges: ";
    cin >> E;

    Graph g(V);

    cout << "Enter edges (u v):\n";

    for (int i = 0; i < E; i++) {

        int u, v;
        cin >> u >> v;

        g.addEdge(u, v);
    }

    int start;

    cout << "Enter starting vertex: ";
    cin >> start;

    g.BFS(start);

    g.DFS(start);

    return 0;
}