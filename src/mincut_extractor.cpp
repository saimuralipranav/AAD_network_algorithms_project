#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; if(!(cin>>n)) return 0;
    int s,t; cin>>s>>t;
    int k; cin>>k;
    // read residual edges
    unordered_map<long long, ll> rescap;
    auto key=[&](int u,int v)->long long{ return ((long long)u<<32) | (unsigned long long)v; };
    for(int i=0;i<k;i++){int u,v; ll c; cin>>u>>v>>c; rescap[key(u,v)] = c; }
    // reconstruct original capacities: cap(u,v) = res(u,v) + res(v,u)
    vector<tuple<int,int,ll>> origEdges;
    unordered_set<long long> seen;
    for(auto &p: rescap){ long long kx = p.first; int u = (int)(kx>>32); int v = (int)(kx & 0xffffffff);
        long long k2 = key(v,u);
        if(seen.count(kx)) continue;
        ll a = p.second;
        ll b = rescap.count(k2)? rescap[k2] : 0;
        if(a+b>0) origEdges.emplace_back(u,v,a+b);
        seen.insert(kx); seen.insert(k2);
    }
    // build adjacency for residual >0
    vector<vector<pair<int,ll>>> rg(n);
    for(auto &p: rescap){ long long kx = p.first; int u = (int)(kx>>32); int v = (int)(kx & 0xffffffff); ll c = p.second; if(c>0) rg[u].push_back({v,c}); }
    // BFS/DFS from s over residual cap >0
    vector<int> vis(n,0); deque<int> dq; dq.push_back(s); vis[s]=1;
    while(!dq.empty()){ int u=dq.front(); dq.pop_front(); for(auto &e: rg[u]){ if(e.second>0 && !vis[e.first]){ vis[e.first]=1; dq.push_back(e.first); } } }
    vector<int> S; vector<int> T;
    for(int i=0;i<n;i++) if(vis[i]) S.push_back(i); else T.push_back(i);
    // find mincut edges using reconstructed original capacities; edges u->v where u in S and v in T and cap>0
    vector<pair<int,int>> cutEdges; ll mincut=0;
    for(auto &e: origEdges){ int u,v; ll c; tie(u,v,c)=e; if(vis[u] && !vis[v] && c>0){ cutEdges.push_back({u,v}); mincut += c; } }
    cout<<"MINCUT_VALUE "<<mincut<<"\n";
    cout<<"S_SET ";
    for(size_t i=0;i<S.size();++i){ if(i) cout<<" "; cout<<S[i]; }
    cout<<"\n";
    cout<<"T_SET ";
    for(size_t i=0;i<T.size();++i){ if(i) cout<<" "; cout<<T[i]; }
    cout<<"\n";
    cout<<"EDGES\n";
    for(auto &p: cutEdges) cout<<p.first<<" "<<p.second<<"\n";
    return 0;
}
