#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
#include <string>
using namespace std;

class EdmondsKarp {
private:
    int V; // Number of vertices
    vector<vector<int>> capacity; // Capacity matrix
    vector<vector<int>> residualGraph; // Residual graph
    
    // BFS to find if there is a path from source to sink
    // Also fills parent array to store the path
    bool bfs(int source, int sink, vector<int>& parent) {
        vector<bool> visited(V, false);
        queue<int> q;
        q.push(source);
        visited[source] = true;
        parent[source] = -1;
        
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            
            for (int v = 0; v < V; v++) {
                if (!visited[v] && residualGraph[u][v] > 0) {
                    parent[v] = u;
                    visited[v] = true;
                    if (v == sink) {
                        return true;
                    }
                    q.push(v);
                }
            }
        }
        return false;
    }
    
public:
    EdmondsKarp(int vertices) {
        V = vertices;
        capacity.resize(V, vector<int>(V, 0));
        residualGraph.resize(V, vector<int>(V, 0));
    }
    
    // Add edge to the graph
    void addEdge(int u, int v, int cap) {
        capacity[u][v] = cap;
    }
    
    // Edmonds-Karp algorithm to find maximum flow
    int maxFlow(int source, int sink) {
        // Initialize residual graph with original capacities
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                residualGraph[i][j] = capacity[i][j];
            }
        }
        
        vector<int> parent(V);
        int max_flow = 0;
        
        cout << "\n=== Finding Maximum Flow using Edmonds-Karp Algorithm ===\n";
        int iteration = 1;
        
        // While there exists an augmenting path from source to sink
        while (bfs(source, sink, parent)) {
            // Find minimum residual capacity along the path
            int path_flow = INT_MAX;
            cout << "\nIteration " << iteration << ":\n";
            cout << "Augmenting Path: ";
            
            // Build path for display
            vector<int> path;
            for (int v = sink; v != source; v = parent[v]) {
                path.push_back(v);
                int u = parent[v];
                path_flow = min(path_flow, residualGraph[u][v]);
            }
            path.push_back(source);
            reverse(path.begin(), path.end());
            
            for (int i = 0; i < path.size(); i++) {
                cout << path[i];
                if (i < path.size() - 1) cout << " -> ";
            }
            cout << "\nBottleneck capacity: " << path_flow << endl;
            
            // Update residual capacities along the path
            for (int v = sink; v != source; v = parent[v]) {
                int u = parent[v];
                residualGraph[u][v] -= path_flow;
                residualGraph[v][u] += path_flow;
            }
            
            max_flow += path_flow;
            iteration++;
        }
        
        return max_flow;
    }
    
    // Display the residual graph
    void displayResidualGraph() {
        cout << "\n=== Residual Graph ===\n";
        
        // Find max width needed
        int maxWidth = 1;
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                int width = to_string(residualGraph[i][j]).length();
                maxWidth = max(maxWidth, width);
            }
        }
        maxWidth = max(maxWidth, (int)to_string(V-1).length());
        
        cout << "    ";
        for (int i = 0; i < V; i++) {
            cout.width(maxWidth + 2);
            cout << i;
        }
        cout << endl;
        
        for (int i = 0; i < V; i++) {
            cout.width(maxWidth);
            cout << i << " [";
            for (int j = 0; j < V; j++) {
                cout.width(maxWidth + 2);
                cout << residualGraph[i][j];
            }
            cout << " ]\n";
        }
    }
    
    // Display original capacity graph
    void displayCapacityGraph() {
        cout << "\n=== Original Capacity Graph ===\n";
        
        // Find max width needed
        int maxWidth = 1;
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                int width = to_string(capacity[i][j]).length();
                maxWidth = max(maxWidth, width);
            }
        }
        maxWidth = max(maxWidth, (int)to_string(V-1).length());
        
        cout << "    ";
        for (int i = 0; i < V; i++) {
            cout.width(maxWidth + 2);
            cout << i;
        }
        cout << endl;
        
        for (int i = 0; i < V; i++) {
            cout.width(maxWidth);
            cout << i << " [";
            for (int j = 0; j < V; j++) {
                cout.width(maxWidth + 2);
                cout << capacity[i][j];
            }
            cout << " ]\n";
        }
    }
    
    // Display flow on edges
    void displayFlow() {
        cout << "\n=== Flow on Edges ===\n";
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (capacity[i][j] > 0) {
                    int flow = capacity[i][j] - residualGraph[i][j];
                    cout << "Edge " << i << " -> " << j << ": Flow = " << flow 
                         << " / Capacity = " << capacity[i][j] << endl;
                }
            }
        }
    }
};

int main() {
    int vertices, edges;
    
    cout << "Enter number of vertices: ";
    cin >> vertices;
    
    EdmondsKarp ek(vertices);
    
    cout << "Enter number of edges: ";
    cin >> edges;
    
    cout << "Enter edges (format: source destination capacity):\n";
    for (int i = 0; i < edges; i++) {
        int u, v, cap;
        cin >> u >> v >> cap;
        ek.addEdge(u, v, cap);
    }
    
    int source, sink;
    cout << "Enter source vertex: ";
    cin >> source;
    cout << "Enter sink vertex: ";
    cin >> sink;
    
    // Display original graph
    ek.displayCapacityGraph();
    
    // Find maximum flow
    int max_flow = ek.maxFlow(source, sink);
    
    // Display results
    cout << "\n=================================\n";
    cout << "MAXIMUM FLOW: " << max_flow << endl;
    cout << "=================================\n";
    
    // Display residual graph
    ek.displayResidualGraph();
    
    // Display flow on each edge
    ek.displayFlow();
    
    return 0;
}
