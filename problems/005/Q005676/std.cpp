#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 300010;
int n, m, dfn[N], low[N], tot, c[N], cnt;
struct edge
{
    int y, id;
};
vector<edge> v[N];
bool cut[M];
void dfs(int x, int from)
{
    dfn[x] = low[x] = ++tot;
    for (auto [y, id] : v[x])
    {
        if (id == from)
            continue;
        if (!dfn[y])
        {
            dfs(y, id);
            low[x] = min(low[x], low[y]);
            if (low[y] > dfn[x])
                cut[id] = 1;
        }
        else
            low[x] = min(low[x], dfn[y]);
    }
}
void paint(int x)
{
    c[x] = cnt;
    for (auto [y, id] : v[x])
        if (!cut[id] && !c[y])
            paint(y);
}
vector<int> g[N];
void build()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
    dfs(1, 0);
    for (int i = 1; i <= n; ++i)
        if (!c[i])
        {
            ++cnt;
            paint(i);
        }
    for (int x = 1; x <= n; ++x)
        for (auto [y, id] : v[x])
            if (cut[id])
                g[c[x]].push_back(c[y]);
}

int d[N], f[18][N], a[N], b[N];
void init(int x, int p)
{
    d[x] = d[p] + 1;
    f[0][x] = p;
    for (int i = 1; i < 18; ++i)
        f[i][x] = f[i - 1][f[i - 1][x]];
    for (int y : g[x])
        if (y != p)
            init(y, x);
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
        if (f[i][x] != f[i][y])
        {
            x = f[i][x];
            y = f[i][y];
        }
    return f[0][x];
}
bool work(int x, int p)
{
    for (int y : g[x])
    {
        if (y == p)
            continue;
        if (!work(y, x))
            return 0;
        a[x] += a[y];
        b[x] += b[y];
    }
    return !a[x] || !b[x];
}
int main()
{
    build();
    init(1, 0);
    int q;
    cin >> q;
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        x = c[x];
        y = c[y];
        int z = lca(x, y);
        ++a[x];
        --a[z];
        ++b[y];
        --b[z];
    }
    puts(work(1, 0) ? "YES" : "NO");
}
