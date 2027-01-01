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
int a[N];
long long b[N], g[N * 4];
void change(int u, int l, int r, int x, long long w)
{
    if (l == r)
    {
        g[u] = abs(w);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        change(u * 2, l, mid, x, w);
    else
        change(u * 2 + 1, mid + 1, r, x, w);
    g[u] = gcd(g[u * 2], g[u * 2 + 1]);
}
long long query(int u, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return g[u];
    int mid = (l + r) / 2;
    long long res = 0;
    if (x <= mid)
        res = query(u * 2, l, mid, x, y);
    if (y > mid)
        res = gcd(res, query(u * 2 + 1, mid + 1, r, x, y));
    return res;
}
long long solve(int x, int y)
{
    long long ans = 0;
    while (top[x] != top[y])
    {
        if (d[top[x]] < d[top[y]])
            swap(x, y);
        ans = gcd(ans, query(1, 1, n, dfn[top[x]], dfn[x]));
        x = fa[top[x]];
    }
    if (d[x] > d[y])
        swap(x, y);
    if (x != y)
        ans = gcd(ans, query(1, 1, n, dfn[x] + 1, dfn[y]));
    return ans;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d", &fa[i]);
        v[fa[i]].push_back(i);
    }
    dfs(1);
    split(1, 1);
    for (int i = 2; i <= n; ++i)
    {
        b[i] = a[i] - a[fa[i]];
        change(1, 1, n, dfn[i], b[i]);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            if (x == 1)
                continue;
            b[x] += y;
            change(1, 1, n, dfn[x], b[x]);
        }
        else
            printf("%lld\n", solve(x, y));
    }
}
