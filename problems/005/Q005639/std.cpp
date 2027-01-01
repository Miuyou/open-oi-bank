#include <bits/stdc++.h>
using namespace std;
const int N = 100010, M = 200010;
int n, m, fa[N];
struct edge
{
    int x, y, w;
} a[M];
bool cmp(edge x, edge y)
{
    return x.w < y.w;
}
int find(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = find(fa[x]);
}
void read()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        fa[i] = i;
    for (int i = 1; i <= m; ++i)
        cin >> a[i].x >> a[i].y >> a[i].w;
    sort(a + 1, a + m + 1, cmp);
}

struct info
{
    int a, b;
};
struct road
{
    int y, w;
};
vector<road> v[N];
info g[17][N];
int d[N], f[17][N];
bool used[M];
info merge(info x, info y)
{
    if (x.a < y.a)
        swap(x, y);
    if (x.a == y.a)
        return {x.a, max(x.b, y.b)};
    return {x.a, max(x.b, y.a)};
}
void dfs(int x, int p)
{
    f[0][x] = p;
    d[x] = d[p] + 1;
    for (int i = 1; i < 17; ++i)
    {
        int y = f[i - 1][x];
        f[i][x] = f[i - 1][y];
        g[i][x] = merge(g[i - 1][x], g[i - 1][y]);
    }
    for (auto [y, w] : v[x])
        if (y != p)
        {
            g[0][y] = {w, 0};
            dfs(y, x);
        }
}
info query(int x, int y)
{
    info t = {0, 0};
    if (d[x] < d[y])
        swap(x, y);
    for (int i = 16; i >= 0; --i)
        if (d[f[i][x]] >= d[y])
        {
            t = merge(t, g[i][x]);
            x = f[i][x];
        }
    if (x == y)
        return t;
    for (int i = 16; i >= 0; --i)
        if (f[i][x] != f[i][y])
        {
            t = merge(t, merge(g[i][x], g[i][y]));
            x = f[i][x];
            y = f[i][y];
        }
    return merge(t, merge(g[0][x], g[0][y]));
}
int main()
{
    read();
    long long sum = 0;
    for (int i = 1; i <= m; ++i)
    {
        auto [x, y, w] = a[i];
        if (find(x) == find(y))
            continue;
        fa[find(x)] = find(y);
        sum += w;
        used[i] = 1;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    dfs(1, 0);
    int ans = INT_MAX;
    for (int i = 1; i <= m; ++i)
        if (!used[i])
        {
            auto [x, y, w] = a[i];
            auto [u, second] = query(x, y);
            int z = w == u ? second : u;
            if (z)
                ans = min(ans, w - z);
        }
    cout << (ans == INT_MAX ? -1 : sum + ans);
}
