#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, fa[18][N], dep[N], sz[N];
struct edge
{
    int y, w;
};
vector<edge> v[N];
long long d[N];
void dfs(int x, int f)
{
    dep[x] = dep[f] + 1;
    fa[0][x] = f;
    sz[x] = 1;
    for (int i = 1; i < 18; ++i)
        fa[i][x] = fa[i - 1][fa[i - 1][x]];
    for (auto [y, w] : v[x])
        if (y != f)
        {
            d[y] = d[x] + w;
            dfs(y, x);
            sz[x] += sz[y];
        }
}
void read()
{
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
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

int main()
{
    scanf("%d%d", &n, &q);
    read();
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        int z = lca(x, y);
        long long len = d[x] + d[y] - 2 * d[z];
        bool rev = d[x] <= d[y];
        int u = rev ? y : x, t = u;
        for (int i = 17; i >= 0; --i)
        {
            int p = fa[i][t];
            if (p && 2 * (d[u] - d[p]) <= len - rev)
                t = p;
        }
        printf("%d\n", rev ? n - sz[t] : sz[t]);
    }
}
