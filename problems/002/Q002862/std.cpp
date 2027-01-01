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
int st[M], top;
int a[M], b[M], mx, mark[N], d[N], f[18][N], root[N];
vector<int> g[N];
void link_node(int x)
{
    if (mark[x] == mx)
        return;
    mark[x] = mx;
    g[x].push_back(mx);
    g[mx].push_back(x);
}
void take(int last)
{
    mx++;
    while (true)
    {
        int i = st[top--];
        link_node(a[i]);
        link_node(b[i]);
        if (i == last)
            break;
    }
}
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
            st[++top] = e.id;
            dfs(y, e.id);
            low[x] = min(low[x], low[y]);
            if (low[y] >= dfn[x])
                take(e.id);
        }
        else if (dfn[y] < dfn[x])
        {
            st[++top] = e.id;
            low[x] = min(low[x], dfn[y]);
        }
    }
}
void tree(int x, int fa, int r)
{
    root[x] = r;
    f[0][x] = fa;
    d[x] = d[fa] + 1;
    for (int j = 1; j < 18; ++j)
        f[j][x] = f[j - 1][f[j - 1][x]];
    for (int y : g[x])
    {
        if (y != fa)
            tree(y, x, r);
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
int dist(int x, int y)
{
    return d[x] + d[y] - 2 * d[lca(x, y)];
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    mx = n;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d", &a[i], &b[i]);
        v[a[i]].push_back({b[i], i});
        v[b[i]].push_back({a[i], i});
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!dfn[i])
            dfs(i, 0);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!root[i])
            tree(i, 0, i);
    }
    while (q--)
    {
        int s, t, x;
        scanf("%d%d%d", &s, &t, &x);
        if (root[s] != root[t] || root[s] != root[x])
        {
            puts("NO");
            continue;
        }
        puts(dist(s, x) + dist(x, t) - dist(s, t) <= 2 ? "YES" : "NO");
    }
}
