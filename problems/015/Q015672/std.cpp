#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
vector<int> g[N], h[N], ord;
int vis[N], id[N], tot;
void add(int u, int v)
{
    g[u].push_back(v);
    h[v].push_back(u);
}
void dfs(int u)
{
    vis[u] = 1;
    for (int v : g[u])
        if (!vis[v])
            dfs(v);
    ord.push_back(u);
}
void mark(int u)
{
    id[u] = tot;
    for (int v : h[u])
        if (!id[v])
            mark(v);
}
void build(int n)
{
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
            dfs(i);
    reverse(ord.begin(), ord.end());
    for (int u : ord)
    {
        if (!id[u])
        {
            ++tot;
            mark(u);
        }
    }
}
vector<int> out[N];
long long w[N], a[N], b[N], sum[N], f[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> w[i] >> a[i] >> b[i];
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        add(u, v);
    }
    build(n);
    fill(f + 1, f + tot + 1, -inf);
    for (int i = 1; i <= n; ++i)
    {
        int u = id[i];
        sum[u] += w[i];
        f[u] = max(f[u], -b[i]);
        for (int j : g[i])
            if (u != id[j])
                out[u].push_back(id[j]);
    }
    for (int u = tot; u >= 1; --u)
    {
        for (int v : out[u])
            f[u] = max(f[u], f[v]);
        f[u] += sum[u];
    }
    long long best = -inf;
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long z = f[id[i]] - a[i];
        if (z > best)
        {
            best = z;
            cnt = 1;
        }
        else if (z == best)
            ++cnt;
    }
    cout << best << " " << cnt;
}
