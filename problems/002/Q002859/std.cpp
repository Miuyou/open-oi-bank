#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int M = 300000 + 10;
struct edge
{
    int y, id;
};
vector<edge> v[N];
int dfn[N], low[N], tim;
bool cut[M];
int id[N], cnt;
void dfs(int x, int pre)
{
    dfn[x] = low[x] = ++tim;
    for (auto e : v[x])
    {
        int y = e.y;
        if (e.id == pre)
            continue;
        if (!dfn[y])
        {
            dfs(y, e.id);
            low[x] = min(low[x], low[y]);
            if (low[y] > dfn[x])
                cut[e.id] = true;
        }
        else
        {
            low[x] = min(low[x], dfn[y]);
        }
    }
}
void paint(int x)
{
    id[x] = cnt;
    for (auto e : v[x])
    {
        if (!cut[e.id] && !id[e.y])
            paint(e.y);
    }
}
void build(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        if (!dfn[i])
            dfs(i, 0);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (id[i])
            continue;
        cnt++;
        paint(i);
    }
}
int w[M], d[N], f[18][N];
long long sum[N];
vector<edge> g[N];
void tree(int x, int fa)
{
    f[0][x] = fa;
    d[x] = d[fa] + 1;
    for (int j = 1; j < 18; ++j)
        f[j][x] = f[j - 1][f[j - 1][x]];
    for (auto e : g[x])
    {
        if (e.y == fa)
            continue;
        sum[e.y] = sum[x] + w[e.id];
        tree(e.y, x);
    }
}
int lca(int x, int y)
{
    if (d[x] < d[y])
        swap(x, y);
    for (int i = 17; i >= 0; --i)
        if (d[f[i][x]] >= d[y])
            x = f[i][x];
    if (x == y)
        return x;
    for (int i = 17; i >= 0; --i)
    {
        if (f[i][x] != f[i][y])
        {
            x = f[i][x];
            y = f[i][y];
        }
    }
    return f[0][x];
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d%d", &x, &y, &w[i]);
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
    build(n);
    for (int i = 1; i <= n; ++i)
    {
        for (auto e : v[i])
        {
            if (cut[e.id])
                g[id[i]].push_back({id[e.y], e.id});
        }
    }
    tree(1, 0);
    while (q--)
    {
        int a, b;
        scanf("%d%d", &a, &b);
        int x = id[a], y = id[b];
        printf("%lld\n", sum[x] + sum[y] - 2 * sum[lca(x, y)]);
    }
}
