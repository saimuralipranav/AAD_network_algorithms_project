#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Edge{int to; ll cap; int rev;};
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m; if(!(cin>>n>>m)) return 0;
    int s,t; cin>>s>>t;
    vector<vector<Edge>> g(n);
    auto add_edge=[&](int u,int v,ll c){
        g[u].push_back({v,c,(int)g[v].size()});
        g[v].push_back({u,0,(int)g[u].size()-1});
    };
    for(int i=0;i<m;i++){int u,v; ll c; cin>>u>>v>>c; add_edge(u,v,c);}    
    ll flow=0;
    while(true){
        vector<int> parent(n,-1), pe(n,-1);
        queue<int>q; q.push(s); parent[s]=s;
        while(!q.empty() && parent[t]==-1){
            int v=q.front(); q.pop();
            for(int i=0;i<(int)g[v].size();++i){auto &e=g[v][i]; if(e.cap>0 && parent[e.to]==-1){ parent[e.to]=v; pe[e.to]=i; q.push(e.to); }}
        }
        if(parent[t]==-1) break;
        ll aug = LLONG_MAX;
        int v=t;
        while(v!=s){ int pv=parent[v]; auto &e=g[pv][pe[v]]; aug = min(aug, e.cap); v=pv; }
        v=t;
        while(v!=s){ int pv=parent[v]; auto &e=g[pv][pe[v]]; e.cap -= aug; g[v][e.rev].cap += aug; v=pv; }
        flow += aug;
    }
    cout<<"MAXFLOW "<<flow<<"\n";
    cout<<"RESIDUAL\n";
    for(int u=0;u<n;u++) for(auto &e:g[u]) cout<<u<<" "<<e.to<<" "<<e.cap<<"\n";
    return 0;
}
