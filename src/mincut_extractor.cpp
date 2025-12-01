#include <bits/stdc++.h>
using namespace std;
using ll = long long;

static inline long long key(int u, int v) { return ((long long)u << 32) | (unsigned long long)v; }

// Reconstruct original directed edges and capacities from the residual capacities map
vector<tuple<int, int, ll>> reconstruct_original_edges(const unordered_map<long long, ll> &rescap)
{
    vector<tuple<int, int, ll>> origEdges;
    unordered_set<long long> seen;
    for (auto &p : rescap)
    {
        long long kx = p.first;
        if (seen.count(kx))
            continue;
        int u = (int)(kx >> 32);
        int v = (int)(kx & 0xffffffff);
        long long k2 = key(v, u);
        ll a = p.second;
        ll b = rescap.count(k2) ? rescap.at(k2) : 0;
        if (a + b > 0)
            origEdges.emplace_back(u, v, a + b);
        seen.insert(kx);
        seen.insert(k2);
    }
    return origEdges;
}

// Build residual adjacency list for nodes with residual capacity > 0
vector<vector<pair<int, ll>>> build_residual_graph(const unordered_map<long long, ll> &rescap, int n)
{
    vector<vector<pair<int, ll>>> rg(n);
    for (auto &p : rescap)
    {
        long long kx = p.first;
        int u = (int)(kx >> 32);
        int v = (int)(kx & 0xffffffff);
        ll c = p.second;
        if (c > 0)
            rg[u].push_back({v, c});
    }
    return rg;
}

// BFS/DFS from source over residual edges with cap>0 to determine S set
vector<int> reachable_from_source(const vector<vector<pair<int, ll>>> &rg, int s)
{
    int n = (int)rg.size();
    vector<int> vis(n, 0);
    deque<int> dq;
    dq.push_back(s);
    vis[s] = 1;
    while (!dq.empty())
    {
        int u = dq.front();
        dq.pop_front();
        for (const auto &e : rg[u])
        {
            if (e.second > 0 && !vis[e.first])
            {
                vis[e.first] = 1;
                dq.push_back(e.first);
            }
        }
    }
    return vis;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n))
        return 0;
    int s, t;
    cin >> s >> t;
    int k;
    cin >> k;
    unordered_map<long long, ll> rescap;
    for (int i = 0; i < k; i++)
    {
        int u, v;
        ll c;
        cin >> u >> v >> c;
        rescap[key(u, v)] = c;
    }

    auto origEdges = reconstruct_original_edges(rescap);
    auto rg = build_residual_graph(rescap, n);
    auto vis = reachable_from_source(rg, s);

    vector<int> S, T;
    for (int i = 0; i < n; i++)
        (vis[i] ? S : T).push_back(i);

    vector<pair<int, int>> cutEdges;
    ll mincut = 0;
    for (const auto &e : origEdges)
    {
        int u, v;
        ll c;
        tie(u, v, c) = e;
        if (vis[u] && !vis[v] && c > 0)
        {
            cutEdges.emplace_back(u, v);
            mincut += c;
        }
    }

    cout << "MINCUT_VALUE " << mincut << "\n";
    cout << "S_SET ";
    for (size_t i = 0; i < S.size(); ++i)
    {
        if (i)
            cout << " ";
        cout << S[i];
    }
    cout << "\n";
    cout << "T_SET ";
    for (size_t i = 0; i < T.size(); ++i)
    {
        if (i)
            cout << " ";
        cout << T[i];
    }
    cout << "\n";
    cout << "EDGES\n";
    for (auto &p : cutEdges)
        cout << p.first << " " << p.second << "\n";
    return 0;
}
