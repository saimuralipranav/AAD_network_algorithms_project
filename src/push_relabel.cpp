#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Edge
{
    int to;
    ll cap;
    int rev;
};
// Push operation: push up to excess[u] along edge e (modifies graph and excess arrays)
static inline void push_edge(int u, Edge &e, vector<vector<Edge>> &g, vector<ll> &excess, deque<int> &Q, int s, int t)
{
    ll d = min(excess[u], e.cap);
    if (d <= 0)
        return;
    e.cap -= d;
    g[e.to][e.rev].cap += d;
    excess[u] -= d;
    excess[e.to] += d;
    if (excess[e.to] > 0 && e.to != s && e.to != t)
        Q.push_back(e.to);
}

// Relabel operation: increase height[u] to one plus minimum neighbor height with residual capacity
static inline bool relabel_node(int u, vector<vector<Edge>> &g, vector<int> &height, vector<int> &cnt, vector<int> &cur, deque<int> &Q)
{
    int minh = INT_MAX;
    for (auto &e : g[u])
        if (e.cap > 0)
            minh = min(minh, height[e.to]);
    if (minh < INT_MAX)
    {
        int oldh = height[u];
        height[u] = minh + 1;
        if (oldh >= 0 && oldh < (int)cnt.size())
            cnt[oldh]--;
        if (height[u] >= 0 && height[u] < (int)cnt.size())
            cnt[height[u]]++;
        cur[u] = 0;
        Q.push_back(u);
        return true;
    }
    return false;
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
    vector<tuple<int, int, ll>> orig;
    for (int i = 0; i < m; i++)
    {
        int u, v;
        ll c;
        cin >> u >> v >> c;
        add_edge(u, v, c);
        orig.emplace_back(u, v, c);
    }
    vector<ll> excess(n, 0);
    vector<int> height(n, 0), cnt(2 * n + 5, 0);
    vector<int> cur(n, 0);
    for (auto &e : g[s])
    {
        if (e.cap > 0)
        {
            excess[s] -= e.cap;
            excess[e.to] += e.cap;
            g[e.to][e.rev].cap += e.cap;
            e.cap = 0;
        }
    }
    height[s] = n;
    cnt[0] = n - 1;
    cnt[n] = 1;
    deque<int> Q;
    for (int i = 0; i < n; i++)
        if (i != s && i != t && excess[i] > 0)
            Q.push_back(i);
    // use helper functions push_edge and relabel_node declared above
    while (!Q.empty())
    {
        int u = Q.front();
        Q.pop_front();
        if (excess[u] <= 0)
            continue;
        bool pushed = false;
        for (int &i = cur[u]; i < (int)g[u].size(); ++i)
        {
            Edge &e = g[u][i];
            if (e.cap > 0 && height[u] == height[e.to] + 1)
            {
                push_edge(u, e, g, excess, Q, s, t);
                pushed = true;
                if (excess[u] == 0)
                    break;
            }
        }
        if (excess[u] == 0)
            continue;
        // relabel
        // attempt relabel using helper
        relabel_node(u, g, height, cnt, cur, Q);
    }
    // The total flow into the sink equals its final excess
    ll flow = excess[t];
    cout << "MAXFLOW " << flow << "\n";
    cout << "RESIDUAL\n";
    for (int u = 0; u < n; u++)
        for (auto &e : g[u])
            cout << u << " " << e.to << " " << e.cap << "\n";
    return 0;
}
