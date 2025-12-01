#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Edge
{
    int to;
    ll cap;
    int rev;
};
// Build level graph using BFS. Returns true if sink is reachable.
static bool bfs_level(int s, int t, const vector<vector<Edge>> &g, vector<int> &level)
{
    int n = (int)g.size();
    level.assign(n, -1);
    queue<int> q;
    level[s] = 0;
    q.push(s);
    while (!q.empty())
    {
        int v = q.front();
        q.pop();
        for (const auto &e : g[v])
        {
            if (e.cap > 0 && level[e.to] < 0)
            {
                level[e.to] = level[v] + 1;
                q.push(e.to);
            }
        }
    }
    return level[t] >= 0;
}

// DFS to find blocking flow along level graph
static ll dfs_block(int v, int t, ll f, vector<vector<Edge>> &g, const vector<int> &level, vector<int> &it)
{
    if (v == t)
        return f;
    for (int &i = it[v]; i < (int)g[v].size(); ++i)
    {
        Edge &e = g[v][i];
        if (e.cap > 0 && level[e.to] == level[v] + 1)
        {
            ll pushed = dfs_block(e.to, t, min(f, e.cap), g, level, it);
            if (pushed > 0)
            {
                e.cap -= pushed;
                g[e.to][e.rev].cap += pushed;
                return pushed;
            }
        }
    }
    return 0;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m))
        return 0;
    int s, t;
    cin >> s >> t;
    vector<vector<Edge>> g(n);
    auto add_edge = [&](int u, int v, ll c)
    {
        g[u].push_back({v, c, (int)g[v].size()});
        g[v].push_back({u, 0, (int)g[u].size() - 1});
    };
    for (int i = 0; i < m; i++)
    {
        int u, v;
        ll c;
        cin >> u >> v >> c;
        add_edge(u, v, c);
    }
    ll flow = 0;
    vector<int> level, it;
    while (bfs_level(s, t, g, level))
    {
        it.assign(n, 0);
        while (true)
        {
            ll pushed = dfs_block(s, t, (ll)9e18, g, level, it);
            if (!pushed)
                break;
            flow += pushed;
        }
    }
    cout << "MAXFLOW " << flow << "\n";
    cout << "RESIDUAL\n";
    for (int u = 0; u < n; u++)
    {
        for (auto &e : g[u])
        {
            cout << u << " " << e.to << " " << e.cap << "\n";
        }
    }
    return 0;
}
