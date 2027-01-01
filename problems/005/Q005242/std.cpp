#include <bits/stdc++.h>
using namespace std;
const int N = 100010, M = N * 55;
int n, rt[N], ls[M], rs[M], tot;
int mx[M], best[N], a[N], b[N];
long long sum[M], ans[N];
vector<int> v[N];
void up(int p)
{
    int x = ls[p], y = rs[p];
    mx[p] = max(mx[x], mx[y]);
    sum[p] = 0;
    if (mx[x] == mx[p])
        sum[p] += sum[x];
    if (mx[y] == mx[p])
        sum[p] += sum[y];
}
void add(int &p, int l, int r, int x, int d)
{
    if (!p)
        p = ++tot;
    if (l == r)
    {
        mx[p] += d;
        sum[p] = l;
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        add(ls[p], l, m, x, d);
    else
        add(rs[p], m + 1, r, x, d);
    up(p);
}
int merge(int p, int q, int l, int r)
{
    if (!p || !q)
        return p + q;
    if (l == r)
    {
        mx[p] += mx[q];
        return p;
    }
    int m = (l + r) / 2;
    ls[p] = merge(ls[p], ls[q], l, m);
    rs[p] = merge(rs[p], rs[q], m + 1, r);
    up(p);
    return p;
}
void work(int x, int f)
{
    for (int y : v[x])
        if (y != f)
        {
            work(y, x);
            rt[x] = merge(rt[x], rt[y], 1, n);
        }
    ans[x] = sum[rt[x]];
    best[x] = mx[rt[x]];
}

int fa[N][18], dep[N];

int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    for (int i = 17; i >= 0; --i)
        if (dep[fa[x][i]] >= dep[y])
            x = fa[x][i];
    if (x == y)
        return x;
    for (int i = 17; i >= 0; --i)
        if (fa[x][i] != fa[y][i])
        {
            x = fa[x][i];
            y = fa[y][i];
        }
    return fa[x][0];
}
void dfs(int x, int f)
{
    fa[x][0] = f;
    dep[x] = dep[f] + 1;
    for (int i = 1; i < 18; ++i)
        fa[x][i] = fa[fa[x][i - 1]][i - 1];

    for (int y : v[x])
        if (y != f)
            dfs(y, x);
}

int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i < n; ++i)
    {
        cin >> a[i] >> b[i];
        v[a[i]].push_back(b[i]);
        v[b[i]].push_back(a[i]);
    }
    dfs(1, 0);
    while (q--)
    {
        int x, y, k, w;
        cin >> x >> y >> k >> w;
        int z = lca(x, y);
        add(rt[x], 1, n, k, w);
        add(rt[y], 1, n, k, w);
        add(rt[z], 1, n, k, -2 * w);
    }
    work(1, 0);
    for (int i = 1; i < n; ++i)
    {
        int x = dep[a[i]] > dep[b[i]] ? a[i] : b[i];
        cout << best[x] << ' ' << (best[x] ? ans[x] : 0) << '\n';
    }
}
