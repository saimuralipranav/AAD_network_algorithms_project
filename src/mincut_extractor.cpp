/*
 * Min-Cut Extractor
 * 
 * Given the residual graph after computing max flow, this program extracts:
 * 1. The min-cut value
 * 2. The S set (reachable from source in residual graph)
 * 3. The T set (not reachable from source)
 * 4. The cut edges (edges from S to T)
 * 
 * Input format:
 *   n (number of nodes)
 *   s t (source and sink)
 *   k (number of residual edges)
 *   u v cap (k lines of residual edges)
 */

#include <iostream>
#include <vector>
#include <queue>
#include <map>

using namespace std;

// Global variables
int n, source, sink;

// Edge key: combine two integers into one long long for map lookup
long long makeKey(int u, int v) {
    return ((long long)u << 32) | ((unsigned int)v);
}

// Extract u and v from key
void extractKey(long long key, int &u, int &v) {
    u = (int)(key >> 32);
    v = (int)(key & 0xffffffff);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    
    // Read number of nodes
    if (!(cin >> n)) {
        return 0;
    }
    
    // Read source and sink
    cin >> source >> sink;
    
    // Read number of residual edges
    int numEdges;
    cin >> numEdges;
    
    // Read residual capacities into a map
    map<long long, long long> residualCap;
    
    for (int i = 0; i < numEdges; i++) {
        int u, v;
        long long cap;
        cin >> u >> v >> cap;
        residualCap[makeKey(u, v)] = cap;
    }
    
    // Reconstruct original edge capacities
    // For each edge (u,v), original capacity = residual(u,v) + residual(v,u)
    vector<int> origU;
    vector<int> origV;
    vector<long long> origCap;
    map<long long, int> processed;
    
    for (map<long long, long long>::iterator it = residualCap.begin(); 
         it != residualCap.end(); ++it) {
        
        long long key = it->first;
        
        // Skip if already processed
        if (processed.find(key) != processed.end()) {
            continue;
        }
        
        int u, v;
        extractKey(key, u, v);
        
        long long reverseKey = makeKey(v, u);
        
        // Get forward and reverse residual capacities
        long long forwardCap = it->second;
        long long reverseCap = 0;
        
        if (residualCap.find(reverseKey) != residualCap.end()) {
            reverseCap = residualCap[reverseKey];
        }
        
        // Original capacity is sum of residuals
        long long totalCap = forwardCap + reverseCap;
        
        if (totalCap > 0) {
            origU.push_back(u);
            origV.push_back(v);
            origCap.push_back(totalCap);
        }
        
        // Mark both directions as processed
        processed[key] = 1;
        processed[reverseKey] = 1;
    }
    
    // Build adjacency list for residual graph (only edges with cap > 0)
    vector<vector<int> > residualAdj(n);
    
    for (map<long long, long long>::iterator it = residualCap.begin(); 
         it != residualCap.end(); ++it) {
        
        if (it->second > 0) {
            int u, v;
            extractKey(it->first, u, v);
            residualAdj[u].push_back(v);
        }
    }
    
    // BFS from source to find reachable nodes (S set)
    vector<int> visited(n, 0);
    queue<int> bfsQueue;
    
    bfsQueue.push(source);
    visited[source] = 1;
    
    while (!bfsQueue.empty()) {
        int u = bfsQueue.front();
        bfsQueue.pop();
        
        for (int i = 0; i < (int)residualAdj[u].size(); i++) {
            int v = residualAdj[u][i];
            if (visited[v] == 0) {
                visited[v] = 1;
                bfsQueue.push(v);
            }
        }
    }
    
    // Partition nodes into S (reachable) and T (not reachable)
    vector<int> setS;
    vector<int> setT;
    
    for (int i = 0; i < n; i++) {
        if (visited[i] == 1) {
            setS.push_back(i);
        } else {
            setT.push_back(i);
        }
    }
    
    // Find min-cut edges: edges from S to T with positive original capacity
    vector<int> cutU;
    vector<int> cutV;
    long long mincutValue = 0;
    
    for (int i = 0; i < (int)origU.size(); i++) {
        int u = origU[i];
        int v = origV[i];
        long long cap = origCap[i];
        
        // Edge from S to T
        if (visited[u] == 1 && visited[v] == 0 && cap > 0) {
            cutU.push_back(u);
            cutV.push_back(v);
            mincutValue += cap;
        }
    }
    
    // Output results
    cout << "MINCUT_VALUE " << mincutValue << "\n";
    
    cout << "S_SET ";
    for (int i = 0; i < (int)setS.size(); i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << setS[i];
    }
    cout << "\n";
    
    cout << "T_SET ";
    for (int i = 0; i < (int)setT.size(); i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << setT[i];
    }
    cout << "\n";
    
    cout << "EDGES\n";
    for (int i = 0; i < (int)cutU.size(); i++) {
        cout << cutU[i] << " " << cutV[i] << "\n";
    }
    
    return 0;
}
