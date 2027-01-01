#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
struct Info
{
    int w, cnt;
    void add(Info t)
    {
        if (!cnt || w > t.w)
            *this = t;
        else if (w == t.w)
            cnt += t.cnt;
    }
};
Info up[N], branch[N];
int dfn[N], low[N], dep[N], path[N], timer;
long long cost[N], ways[N];
vector<pair<int, int>> g[N];
void take(int u, Info t)
{
    cost[u] += t.w;
    ways[u] = ways[u] * t.cnt % mod;
}
void dfs(int u, int p)
{
    dfn[u] = low[u] = ++timer;
    dep[u] = dep[p] + 1;
    path[dep[u]] = u;
    ways[u] = 1;
    for (auto [v, w] : g[u])
    {
        if (v == p)
            continue;
        if (!dfn[v])
        {
            branch[v].add({w, 1});
            up[v].add({w, 1});
            dfs(v, u);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u])
                take(u, branch[v]);
            else
                up[u].add(branch[v]);
        }
        else if (dfn[v] < dfn[u])
        {
            low[u] = min(low[u], dfn[v]);
            up[u].add({w, 1});
            int x = path[dep[v] + 1];
            branch[x].add({w, 1});
        }
    }
    if (up[u].cnt)
        take(u, up[u]);
}
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    dfs(1, 0);
    for (int i = 1; i <= n; ++i)
        cout << cost[i] << " " << ways[i] << "\n";
}
