/*
 * Push-Relabel Algorithm for Maximum Flow
 * 
 * Time Complexity: O(V^2 * E)
 * With FIFO selection: O(V^3)
 * 
 * Maintains preflow (excess at nodes) and pushes flow until valid flow is achieved.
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
vector<long long> excess;
vector<int> height;
vector<int> currentEdge;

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

// Push flow from node u through edge at index edgeIdx
void push(int u, int edgeIdx, queue<int> &activeQueue, vector<int> &inQueue) {
    Edge &e = adj[u][edgeIdx];
    
    // Amount to push: min of excess and edge capacity
    long long pushAmt = excess[u];
    if (e.cap < pushAmt) {
        pushAmt = e.cap;
    }
    
    if (pushAmt <= 0) {
        return;
    }
    
    // Update edge capacities
    e.cap -= pushAmt;
    adj[e.to][e.rev].cap += pushAmt;
    
    // Update excess values
    excess[u] -= pushAmt;
    excess[e.to] += pushAmt;
    
    // Add destination to queue if it has excess and is not source/sink
    if (excess[e.to] > 0 && e.to != source && e.to != sink) {
        if (inQueue[e.to] == 0) {
            activeQueue.push(e.to);
            inQueue[e.to] = 1;
        }
    }
}

// Relabel node u to minimum valid height
void relabel(int u) {
    int minHeight = INT_MAX;
    
    for (int i = 0; i < (int)adj[u].size(); i++) {
        Edge e = adj[u][i];
        if (e.cap > 0 && height[e.to] < minHeight) {
            minHeight = height[e.to];
        }
    }
    
    if (minHeight < INT_MAX) {
        height[u] = minHeight + 1;
    }
}

// Discharge excess from node u
void discharge(int u, queue<int> &activeQueue, vector<int> &inQueue) {
    while (excess[u] > 0) {
        if (currentEdge[u] >= (int)adj[u].size()) {
            // All edges exhausted, relabel and reset
            relabel(u);
            currentEdge[u] = 0;
        } else {
            Edge &e = adj[u][currentEdge[u]];
            
            if (e.cap > 0 && height[u] == height[e.to] + 1) {
                // Can push flow
                push(u, currentEdge[u], activeQueue, inQueue);
            } else {
                // Cannot push, try next edge
                currentEdge[u]++;
            }
        }
    }
}

// Compute maximum flow using Push-Relabel algorithm
long long maxFlow() {
    // Initialize
    excess.assign(n, 0);
    height.assign(n, 0);
    currentEdge.assign(n, 0);
    
    // Set source height to n
    height[source] = n;
    
    // Saturate all edges from source
    for (int i = 0; i < (int)adj[source].size(); i++) {
        Edge &e = adj[source][i];
        if (e.cap > 0) {
            excess[source] -= e.cap;
            excess[e.to] += e.cap;
            adj[e.to][e.rev].cap += e.cap;
            e.cap = 0;
        }
    }
    
    // Initialize queue with active nodes (nodes with excess, excluding source and sink)
    queue<int> activeQueue;
    vector<int> inQueue(n, 0);
    
    for (int i = 0; i < n; i++) {
        if (i != source && i != sink && excess[i] > 0) {
            activeQueue.push(i);
            inQueue[i] = 1;
        }
    }
    
    // Process active nodes
    while (!activeQueue.empty()) {
        int u = activeQueue.front();
        activeQueue.pop();
        inQueue[u] = 0;
        
        if (excess[u] > 0) {
            discharge(u, activeQueue, inQueue);
        }
    }
    
    // Max flow equals excess at sink
    return excess[sink];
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
