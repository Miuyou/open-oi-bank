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
struct node
{
    long long sum, pre, suf;
} t[N * 4];
struct segment
{
    int l, r;
};
int a[N], id[N];
void change(int p, int l, int r, int x, int w)
{
    if (l == r)
    {
        t[p] = {w, w, w};
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, w);
    else
        change(p * 2 + 1, mid + 1, r, x, w);
    node u = t[p * 2], z = t[p * 2 + 1];
    t[p] = {u.sum + z.sum, max(u.pre, u.sum + z.pre), max(z.suf, z.sum + u.suf)};
}
int find_stop(int p, int l, int r, int L, int R, bool rev, long long &b)
{
    if (L <= l && r <= R)
    {
        if ((rev ? t[p].suf : t[p].pre) <= b)
        {
            b -= t[p].sum;
            return 0;
        }
        if (l == r)
            return id[l];
    }
    int mid = (l + r) / 2, res = 0;
    if (!rev && L <= mid)
        res = find_stop(p * 2, l, mid, L, R, rev, b);
    if (!res && R > mid)
        res = find_stop(p * 2 + 1, mid + 1, r, L, R, rev, b);
    if (!res && rev && L <= mid)
        res = find_stop(p * 2, l, mid, L, R, rev, b);
    return res;
}
int solve(int x, int y, long long b)
{
    vector<segment> down;
    while (top[x] != top[y])
    {
        if (d[top[x]] > d[top[y]])
        {
            int res = find_stop(1, 1, n, dfn[top[x]], dfn[x], true, b);
            if (res)
                return res;
            x = fa[top[x]];
        }
        else
        {
            down.push_back({dfn[top[y]], dfn[y]});
            y = fa[top[y]];
        }
    }
    int l = dfn[x], r = dfn[y];
    int res = find_stop(1, 1, n, min(l, r), max(l, r), l > r, b);
    if (res)
        return res;
    reverse(down.begin(), down.end());
    for (auto e : down)
    {
        res = find_stop(1, 1, n, e.l, e.r, false, b);
        if (res)
            return res;
    }
    return 0;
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
    for (int i = 1; i <= n; ++i)
    {
        id[dfn[i]] = i;
        change(1, 1, n, dfn[i], a[i]);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
            change(1, 1, n, dfn[x], y);
        else
        {
            long long b;
            scanf("%lld", &b);
            printf("%d\n", solve(x, y, b));
        }
    }
}
