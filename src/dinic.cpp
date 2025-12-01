/*
 * Dinic's Algorithm for Maximum Flow
 * 
 * Time Complexity: O(V^2 * E)
 * For unit capacity graphs: O(E * sqrt(V))
 * 
 * Uses BFS to build level graph and DFS to find blocking flows.
 */

#include <iostream>
#include <vector>
#include <queue>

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
vector<int> level;
vector<int> iter;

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

// BFS to build level graph
// Returns true if sink is reachable from source
bool bfs() {
    level.assign(n, -1);
    queue<int> q;
    
    level[source] = 0;
    q.push(source);
    
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        
        for (int i = 0; i < (int)adj[u].size(); i++) {
            Edge e = adj[u][i];
            if (e.cap > 0 && level[e.to] < 0) {
                level[e.to] = level[u] + 1;
                q.push(e.to);
            }
        }
    }
    
    return level[sink] >= 0;
}

// DFS to find augmenting path in level graph
// Returns the flow pushed along the path
long long dfs(int u, long long flow) {
    if (u == sink) {
        return flow;
    }
    
    for (int &i = iter[u]; i < (int)adj[u].size(); i++) {
        Edge &e = adj[u][i];
        
        if (e.cap > 0 && level[e.to] == level[u] + 1) {
            long long minCap = (flow < e.cap) ? flow : e.cap;
            long long pushed = dfs(e.to, minCap);
            
            if (pushed > 0) {
                e.cap -= pushed;
                adj[e.to][e.rev].cap += pushed;
                return pushed;
            }
        }
    }
    
    return 0;
}

// Compute maximum flow using Dinic's algorithm
long long maxFlow() {
    long long totalFlow = 0;
    
    // While there exists an augmenting path
    while (bfs()) {
        iter.assign(n, 0);
        
        // Find all blocking flows in current level graph
        while (true) {
            long long pushed = dfs(source, INF);
            if (pushed == 0) {
                break;
            }
            totalFlow += pushed;
        }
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
