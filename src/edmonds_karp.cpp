/*
 * Edmonds-Karp Algorithm for Maximum Flow
 * 
 * Time Complexity: O(V * E^2)
 * 
 * This is Ford-Fulkerson with BFS to find augmenting paths.
 * BFS guarantees shortest augmenting paths are found first.
 */

#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

// Edge structure for adjacency list
struct Edge {
    int to;         // destination node
    long long cap;  // remaining capacity
    int rev;        // index of reverse edge in adj[to]
};

// Global variables
int n, m, source, sink;
vector<vector<Edge> > adj;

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

// BFS to find shortest augmenting path
// Returns the bottleneck capacity, or 0 if no path exists
// parent[v] stores the parent node, parentEdge[v] stores the edge index
long long bfs(vector<int> &parent, vector<int> &parentEdge) {
    parent.assign(n, -1);
    parentEdge.assign(n, -1);
    
    queue<int> q;
    parent[source] = source;
    q.push(source);
    
    while (!q.empty() && parent[sink] == -1) {
        int u = q.front();
        q.pop();
        
        for (int i = 0; i < (int)adj[u].size(); i++) {
            Edge e = adj[u][i];
            if (e.cap > 0 && parent[e.to] == -1) {
                parent[e.to] = u;
                parentEdge[e.to] = i;
                q.push(e.to);
            }
        }
    }
    
    // No path found
    if (parent[sink] == -1) {
        return 0;
    }
    
    // Find bottleneck capacity
    long long bottleneck = LLONG_MAX;
    int v = sink;
    while (v != source) {
        int u = parent[v];
        int edgeIdx = parentEdge[v];
        if (adj[u][edgeIdx].cap < bottleneck) {
            bottleneck = adj[u][edgeIdx].cap;
        }
        v = u;
    }
    
    return bottleneck;
}

// Compute maximum flow using Edmonds-Karp algorithm
long long maxFlow() {
    long long totalFlow = 0;
    vector<int> parent(n);
    vector<int> parentEdge(n);
    
    while (true) {
        // Find augmenting path using BFS
        long long pathFlow = bfs(parent, parentEdge);
        
        if (pathFlow == 0) {
            break;
        }
        
        // Augment flow along the path
        int v = sink;
        while (v != source) {
            int u = parent[v];
            int edgeIdx = parentEdge[v];
            
            // Decrease capacity of forward edge
            adj[u][edgeIdx].cap -= pathFlow;
            
            // Increase capacity of reverse edge
            int revIdx = adj[u][edgeIdx].rev;
            adj[v][revIdx].cap += pathFlow;
            
            v = u;
        }
        
        totalFlow += pathFlow;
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
