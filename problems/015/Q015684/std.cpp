#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> g[N];
int dfn[N], low[N], fa[N], ord[N], timer;
int id[N], sz[N], sum[N];
void dfs(int u, int p)
{
    fa[u] = p;
    dfn[u] = low[u] = ++timer;
    ord[timer] = u;
    for (int v : g[u])
    {
        if (v == p)
            continue;
        if (!dfn[v])
        {
            dfs(v, u);
            low[u] = min(low[u], low[v]);
        }
        else
            low[u] = min(low[u], dfn[v]);
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1, 0);
    for (int i = 1; i <= n; ++i)
    {
        int u = ord[i], p = fa[u];
        if (!p || low[u] > dfn[p])
            id[u] = u;
        else
            id[u] = id[p];
        ++sz[id[u]];
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int u = ord[i];
        sum[u] = sum[fa[u]];
        if (id[u] == u)
            sum[u] += sz[u];
        ans += sum[u] - 1;
    }
    cout << ans;
}
