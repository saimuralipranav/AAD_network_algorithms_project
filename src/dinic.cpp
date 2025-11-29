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
    vector<int> level, it;
    function<bool()> bfs=[&](){
        level.assign(n,-1);
        queue<int>q; level[s]=0; q.push(s);
        while(!q.empty()){
            int v=q.front(); q.pop();
            for(auto &e:g[v]) if(e.cap>0 && level[e.to]<0){ level[e.to]=level[v]+1; q.push(e.to);}        }
        return level[t]>=0;
    };
    function<ll(int,ll)> dfs=[&](int v, ll f)->ll{
        if(v==t) return f;
        for(int &i=it[v]; i<(int)g[v].size(); ++i){
            Edge &e = g[v][i];
            if(e.cap>0 && level[e.to]==level[v]+1){
                ll ret = dfs(e.to, min(f, e.cap));
                if(ret>0){
                    e.cap -= ret;
                    g[e.to][e.rev].cap += ret;
                    return ret;
                }
            }
        }
        return 0;
    };
    while(bfs()){
        it.assign(n,0);
        while(true){ ll pushed = dfs(s, (ll)9e18); if(!pushed) break; flow += pushed; }
    }
    cout<<"MAXFLOW "<<flow<<"\n";
    cout<<"RESIDUAL\n";
    for(int u=0;u<n;u++){
        for(auto &e:g[u]){
            cout<<u<<" "<<e.to<<" "<<e.cap<<"\n";
        }
    }
    return 0;
}
