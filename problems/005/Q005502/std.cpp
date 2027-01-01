#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, fa[18][N], dep[N];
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
    for (int i = 1; i < 18; ++i)
        fa[i][x] = fa[i - 1][fa[i - 1][x]];
    for (auto [y, w] : v[x])
        if (y != f)
        {
            d[y] = d[x] + w;
            dfs(y, x);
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
        int x, y, k;
        scanf("%d%d%d", &x, &y, &k);
        --k;
        int z = lca(x, y), a = dep[x] - dep[z], b = dep[y] - dep[z];
        if (k > a + b)
            puts("-1 -1");
        else if (k <= a)
        {
            int t = jump(x, k);
            printf("%d %lld\n", t, d[x] - d[t]);
        }
        else
        {
            int t = jump(y, a + b - k);
            printf("%d %lld\n", t, d[x] + d[t] - 2 * d[z]);
        }
    }
}
