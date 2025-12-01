/*
 * Ford-Fulkerson Algorithm for Maximum Flow (DFS version)
 * 
 * Time Complexity: O(E * maxFlow) for integer capacities
 * 
 * Uses DFS to find augmenting paths.
 * Warning: Can be slow for large capacities due to possibly small augmentations.
 */

#include <iostream>
#include <vector>

using namespace std;

const long long INF = 1e18;

// Edge structure for adjacency list
struct Edge {
    int to;         // destination node
    long long cap;  // remaining capacity
    int rev;        // index of reverse edge in adj[to]
};

// Global variables
int n, m, source, sink;
vector<vector<Edge> > adj;
vector<int> visited;

// Add edge from u to v with capacity c
void addEdge(int u, int v, long long c) {
    Edge forward, backward;
    
    forward.to = v;
    forward.cap = c;
    forward.rev = adj[v].size();
    
    backward.to = u;
    backward.cap = 0;
    backward.rev = adj[u].size();
    
    adj[u].push_back(forward);
    adj[v].push_back(backward);
}

// DFS to find an augmenting path
// Returns the flow that can be pushed along this path
long long dfs(int u, long long flow) {
    if (u == sink) {
        return flow;
    }
    
    visited[u] = 1;
    
    for (int i = 0; i < (int)adj[u].size(); i++) {
        Edge &e = adj[u][i];
        
        if (e.cap > 0 && visited[e.to] == 0) {
            // Calculate the minimum of current flow and edge capacity
            long long minCap = (flow < e.cap) ? flow : e.cap;
            
            long long pushed = dfs(e.to, minCap);
            
            if (pushed > 0) {
                // Update edge capacities
                e.cap -= pushed;
                adj[e.to][e.rev].cap += pushed;
                return pushed;
            }
        }
    }
    
    return 0;
}

// Compute maximum flow using Ford-Fulkerson algorithm
long long maxFlow() {
    long long totalFlow = 0;
    
    while (true) {
        // Reset visited array for new DFS
        visited.assign(n, 0);
        
        // Find augmenting path using DFS
        long long pushed = dfs(source, INF);
        
        if (pushed == 0) {
            break;
        }
        
        totalFlow += pushed;
    }
    
    return totalFlow;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    
    // Read input
    if (!(cin >> n >> m)) {
        return 0;
    }
    cin >> source >> sink;
    
    // Initialize adjacency list
    adj.resize(n);
    
    // Read edges
    for (int i = 0; i < m; i++) {
        int u, v;
        long long c;
        cin >> u >> v >> c;
        addEdge(u, v, c);
    }
    
    // Compute max flow
    long long flow = maxFlow();
    
    // Output results
    cout << "MAXFLOW " << flow << "\n";
    cout << "RESIDUAL\n";
    
    for (int u = 0; u < n; u++) {
        for (int i = 0; i < (int)adj[u].size(); i++) {
            Edge e = adj[u][i];
            cout << u << " " << e.to << " " << e.cap << "\n";
        }
    }
    
    return 0;
}
