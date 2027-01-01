#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int ls[N * 18], rs[N * 18], cnt[N * 18], root[N], tot;
int insert(int old, int l, int r, int x)
{
    int p = ++tot;
    cnt[p] = cnt[old] + 1;
    ls[p] = ls[old];
    rs[p] = rs[old];
    if (l == r)
        return p;
    int mid = (l + r) / 2;
    if (x <= mid)
        ls[p] = insert(ls[old], l, mid, x);
    else
        rs[p] = insert(rs[old], mid + 1, r, x);
    return p;
}
int n, a[N], dep[N], fa[N][17];
vector<int> e[N];
void dfs(int u, int f)
{
    dep[u] = dep[f] + 1;
    fa[u][0] = f;
    for (int i = 1; i < 17; ++i)
        fa[u][i] = fa[fa[u][i - 1]][i - 1];
    root[u] = insert(root[f], 1, n, a[u]);
    for (int v : e[u])
        if (v != f)
            dfs(v, u);
}
int lca(int u, int v)
{
    if (dep[u] < dep[v])
        swap(u, v);
    for (int i = 16; i >= 0; --i)
    {
        if (dep[fa[u][i]] >= dep[v])
            u = fa[u][i];
    }
    if (u == v)
        return u;
    for (int i = 16; i >= 0; --i)
    {
        if (fa[u][i] != fa[v][i])
        {
            u = fa[u][i];
            v = fa[v][i];
        }
    }
    return fa[u][0];
}
void kth(int p, int q, int x, int y, int l, int r, int k, int lessCnt)
{
    if (l == r)
    {
        printf("%d %d\n", l, lessCnt);
        return;
    }
    int mid = (l + r) / 2;
    int c = cnt[ls[p]] + cnt[ls[q]] - cnt[ls[x]] - cnt[ls[y]];
    if (k <= c)
        kth(ls[p], ls[q], ls[x], ls[y], l, mid, k, lessCnt);
    else
        kth(rs[p], rs[q], rs[x], rs[y], mid + 1, r, k - c, lessCnt + c);
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i < n; ++i)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1, 0);
    while (q--)
    {
        int u, v, k;
        scanf("%d%d%d", &u, &v, &k);
        int w = lca(u, v);
        kth(root[u], root[v], root[w], root[fa[w][0]], 1, n, k, 0);
    }
}
