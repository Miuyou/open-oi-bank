#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, fa[N], sz[N];
int get(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = get(fa[x]);
}
bool join(int x, int y)
{
    x = get(x);
    y = get(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}
void init(int len)
{
    for (int i = 1; i <= len; ++i)
        fa[i] = i, sz[i] = 1;
}

struct edge
{
    int x, y, w, id;
} a[N];
bool cmp(edge x, edge y)
{
    return x.w < y.w;
}
void read()
{
    scanf("%d%d", &n, &m);
    init(n);
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &a[i].x, &a[i].y, &a[i].w);
        a[i].id = i;
    }
    sort(a + 1, a + m + 1, cmp);
}

struct road
{
    int y, w;
};
vector<road> v[N];
void build()
{
    read();
    for (int i = 1; i <= m; ++i)
    {
        auto [x, y, w, id] = a[i];
        if (!join(x, y))
            continue;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
}

int f[18][N], d[N], mx[18][N], ans[N];
void dfs(int x, int p)
{
    f[0][x] = p;
    d[x] = d[p] + 1;
    for (int i = 1; i < 18; ++i)
    {
        int y = f[i - 1][x];
        f[i][x] = f[i - 1][y];
        mx[i][x] = max(mx[i - 1][x], mx[i - 1][y]);
    }
    for (auto e : v[x])
        if (e.y != p)
        {
            mx[0][e.y] = e.w;
            dfs(e.y, x);
        }
}
int query(int x, int y)
{
    if (d[x] < d[y])
        swap(x, y);
    int res = 0;
    for (int i = 17; i >= 0; --i)
        if (d[f[i][x]] >= d[y])
        {
            res = max(res, mx[i][x]);
            x = f[i][x];
        }
    if (x == y)
        return res;
    for (int i = 17; i >= 0; --i)
        if (f[i][x] != f[i][y])
        {
            res = max({res, mx[i][x], mx[i][y]});
            x = f[i][x];
            y = f[i][y];
        }
    return max({res, mx[0][x], mx[0][y]});
}
int main()
{
    build();
    dfs(1, 0);
    for (int i = 1; i <= m; ++i)
        ans[a[i].id] = a[i].w - query(a[i].x, a[i].y);
    for (int i = 1; i <= m; ++i)
        printf("%d\n", ans[i]);
}
