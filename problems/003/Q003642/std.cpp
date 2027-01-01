#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, fa[N], d[N], sz[N], son[N], top[N], dfn[N], tim;
vector<int> v[N];
void dfs(int x)
{
    d[x] = d[fa[x]] + 1;
    sz[x] = 1;
    for (int y : v[x])
    {
        dfs(y);
        sz[x] += sz[y];
        if (sz[y] > sz[son[x]])
            son[x] = y;
    }
}
void split(int x, int h)
{
    top[x] = h;
    dfn[x] = ++tim;
    if (son[x])
        split(son[x], h);
    for (int y : v[x])
    {
        if (y != son[x])
            split(y, y);
    }
}
long long a[N], b[N];
int lca(int x, int y)
{
    while (top[x] != top[y])
    {
        if (d[top[x]] < d[top[y]])
            swap(x, y);
        x = fa[top[x]];
    }
    return d[x] < d[y] ? x : y;
}
void add(int x, int u, int w)
{
    for (int i = x; i <= n; i += i & -i)
    {
        a[i] += u;
        b[i] += w;
    }
}
long long query(int x)
{
    long long ans = 0;
    for (int i = dfn[x]; i; i -= i & -i)
        ans += a[i] + b[i] * d[x];
    return ans;
}
void change(int x, int z, int u, int w, int skip)
{
    while (top[x] != top[z])
    {
        add(dfn[top[x]], u, w);
        add(dfn[x] + 1, -u, -w);
        x = fa[top[x]];
    }
    if (dfn[z] + skip <= dfn[x])
    {
        add(dfn[z] + skip, u, w);
        add(dfn[x] + 1, -u, -w);
    }
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d", &fa[i]);
        v[fa[i]].push_back(i);
    }
    dfs(1);
    split(1, 1);
    while (q--)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        if (op == 2)
            printf("%lld\n", query(x));
        else
        {
            scanf("%d", &y);
            int z = lca(x, y);
            change(x, z, d[x] + 1, -1, 0);
            change(y, z, d[x] - 2 * d[z] + 1, 1, 1);
        }
    }
}
