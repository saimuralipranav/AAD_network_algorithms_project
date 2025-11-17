#include<bits/stdc++.h>
using namespace std;
 
bool bfs(int s,int t,vector<vector<int>>&graph,vector<int>&parent){
    int n=graph.size();
    vector<bool>vis(n,0);
    queue<int>q;vis[s]=1;
    q.push(s);parent[s]=-1;
    while(!q.empty()){
        int curr=q.front();
        q.pop();
        for(int i=0;i<n;i++){
            if(!vis[i] && graph[curr][i]>0){
                q.push(i);vis[i]=1;parent[i]=curr;
            }
        }
    }
    return vis[t];
}
long long fordFulkerson(vector<vector<int>>&graph,int s,int t){
    int n=graph.size();
    vector<vector<int>>rGraph(n,vector<int>(n,0));
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++)rGraph[i][j]=graph[i][j];
    }
    vector<int>parent(n,-1);
    long long max_flow=0;
    while(bfs(s,t,rGraph,parent)){
        int path_flow=rGraph[parent[t]][t];int curr_node=parent[t];
        while(curr_node!=s){
            path_flow=min(path_flow,rGraph[parent[curr_node]][curr_node]);
            curr_node=parent[curr_node];
        }curr_node=t;
        while(curr_node!=s){
            int prev_node=parent[curr_node];
            rGraph[prev_node][curr_node]-=path_flow;
            rGraph[curr_node][prev_node]+=path_flow;
            curr_node=prev_node;
        }
        max_flow+=path_flow;
		fill(parent.begin(), parent.end(), -1);
    }
    return max_flow;
}
int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    int n,m;cin >> n >> m;
    vector<vector<int>>adj(n+1,vector<int>(n+1,0));
    for(int i=0;i<m;i++){
        int a,b,c;
        cin >> a >> b >> c;
        adj[a][b]=c;
    }
    cout << fordFulkerson(adj,1,n) << endl;
    return 0;
}