#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, fa[18][N], dep[N];
vector<int> v[N];
int a[N], b[N];
void dfs(int x, int f)
{
    dep[x] = dep[f] + 1;
    fa[0][x] = f;
    for (int i = 1; i < 18; ++i)
        fa[i][x] = fa[i - 1][fa[i - 1][x]];
    for (int y : v[x])
        if (y != f)
            dfs(y, x);
}
void read()
{
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        a[i] = x;
        b[i] = y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
}
int jump(int x, int k)
{
    for (int i = 0; i < 18; ++i)
        if (k >> i & 1)
            x = fa[i][x];
    return x;
}
int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    x = jump(x, dep[x] - dep[y]);
    if (x == y)
        return x;
    for (int i = 17; i >= 0; --i)
        if (fa[i][x] != fa[i][y])
        {
            x = fa[i][x];
            y = fa[i][y];
        }
    return fa[0][x];
}

long long u[N], d[N];
void work(int x)
{
    for (int y : v[x])
        if (y != fa[0][x])
        {
            work(y);
            u[x] += u[y];
            d[x] += d[y];
        }
}
int main()
{
    scanf("%d%d", &n, &q);
    read();
    while (q--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        int z = lca(x, y);
        u[x] += w;
        u[z] -= w;
        d[y] += w;
        d[z] -= w;
    }
    work(1);
    for (int i = 1; i < n; ++i)
    {
        int x = a[i], y = b[i];
        if (dep[x] > dep[y])
            printf("%lld %lld\n", u[x], d[x]);
        else
            printf("%lld %lld\n", d[y], u[y]);
    }
}
