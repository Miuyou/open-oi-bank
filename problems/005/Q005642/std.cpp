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
    int y, w, id;
};
vector<road> v[N];
long long sum;
void build()
{
    read();
    for (int i = 1; i <= m; ++i)
    {
        auto [x, y, w, id] = a[i];
        if (!join(x, y))
            continue;
        sum += w;
        v[x].push_back({y, w, id});
        v[y].push_back({x, w, id});
    }
}

int d[N], par[N], id[N], val[N];
long long ans[N];
void dfs(int x, int p)
{
    par[x] = p;
    d[x] = d[p] + 1;
    for (auto e : v[x])
        if (e.y != p)
        {
            id[e.y] = e.id;
            val[e.y] = e.w;
            ans[e.id] = -1;
            dfs(e.y, x);
        }
}
int main()
{
    build();
    init(n);
    fill(ans + 1, ans + m + 1, sum);
    dfs(1, 0);
    for (int i = 1; i <= m; ++i)
    {
        auto e = a[i];
        if (ans[e.id] != sum)
            continue;
        int x = get(e.x), y = get(e.y);
        while (x != y)
        {
            if (d[x] < d[y])
                swap(x, y);
            ans[id[x]] = sum + e.w - val[x];
            fa[x] = get(par[x]);
            x = fa[x];
        }
    }
    for (int i = 1; i <= m; ++i)
        printf("%lld\n", ans[i]);
}
