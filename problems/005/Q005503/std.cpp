#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, fa[18][N], dep[N];
vector<int> v[N];
void dfs(int x, int f)
{
    dep[x] = dep[f] + 1;
    fa[0][x] = f;
    for (int i = 1; i < 18; ++i)
        fa[i][x] = fa[i - 1][fa[i - 1][x]];
    for (int y : v[x])
        if (y != f)
        {
            dfs(y, x);
        }
}
void read()
{
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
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

int k, a[N];
int dist(int x, int y)
{
    return dep[x] + dep[y] - 2 * dep[lca(x, y)];
}
int far(int x)
{
    int y = x, t = 0;
    for (int i = 1; i <= k; ++i)
    {
        int d = dist(x, a[i]);
        if (d > t)
        {
            t = d;
            y = a[i];
        }
    }
    return y;
}
int main()
{
    scanf("%d%d", &n, &q);
    read();
    while (q--)
    {
        scanf("%d", &k);
        for (int i = 1; i <= k; ++i)
            scanf("%d", &a[i]);
        int x = far(a[1]), y = far(x), d = dist(x, y), ans = d + 1 - k;
        for (int i = 1; i <= k; ++i)
            if (dist(x, a[i]) + dist(y, a[i]) != d)
                ans = -1;
        printf("%d\n", ans);
    }
}
