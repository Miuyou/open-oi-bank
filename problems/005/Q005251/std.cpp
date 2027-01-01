#include <bits/stdc++.h>
using namespace std;
const int M = 5500010;
int rt[100010], ls[M], rs[M], mx[M], id[M], tot;
void up(int p)
{
    int x = ls[p], y = rs[p], t = mx[x] >= mx[y] ? x : y;
    mx[p] = mx[t];
    id[p] = id[t];
}
void add(int &p, int l, int r, int x)
{
    if (!p)
        p = ++tot;
    if (l == r)
    {
        ++mx[p];
        id[p] = x;
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        add(ls[p], l, m, x);
    else
        add(rs[p], m + 1, r, x);
    up(p);
}
int cut(int &p, int l, int r, int x, int y)
{
    if (!p || !mx[p] || x > r || y < l)
        return 0;
    if (x <= l && r <= y)
    {
        int u = p;
        p = 0;
        return u;
    }
    int m = (l + r) / 2, u = ++tot;
    ls[u] = cut(ls[p], l, m, x, y);
    rs[u] = cut(rs[p], m + 1, r, x, y);
    up(p);
    up(u);
    return u;
}
int merge(int p, int u, int l, int r)
{
    if (!p || !u)
        return p + u;
    if (l == r)
    {
        mx[p] += mx[u];
        return p;
    }
    int m = (l + r) / 2;
    ls[p] = merge(ls[p], ls[u], l, m);
    rs[p] = merge(rs[p], rs[u], m + 1, r);
    up(p);
    return p;
}
int main()
{
    int n, q, k = 1;
    cin >> n >> q;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        add(rt[1], 1, n, x);
    }
    while (q--)
    {
        int t, x, y, l, r;
        cin >> t >> x;
        if (t == 1)
        {
            cin >> l >> r;
            rt[++k] = cut(rt[x], 1, n, l, r);
        }
        if (t == 2)
        {
            cin >> y;
            rt[x] = merge(rt[x], rt[y], 1, n);
            rt[y] = 0;
        }
        if (t == 3)
            cout << id[rt[x]] << ' ' << mx[rt[x]] << '\n';
    }
}
