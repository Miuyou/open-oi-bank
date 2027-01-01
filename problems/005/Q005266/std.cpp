#include <bits/stdc++.h>
using namespace std;
const int N = 100010, M = N * 38;
int rt[N], ls[M], rs[M], tot;
long long s[M];
void up(int p)
{
    s[p] = s[ls[p]] + s[rs[p]];
}
int build(int l, int r)
{
    int p = ++tot;
    if (l == r)
    {
        cin >> s[p];
        return p;
    }
    int m = (l + r) / 2;
    ls[p] = build(l, m);
    rs[p] = build(m + 1, r);
    up(p);
    return p;
}
int edit(int u, int v, int l, int r, int x, int y, int d)
{
    if (l > y || r < x)
        return u;
    if (v && x <= l && r <= y)
        return v;
    int p = ++tot;
    if (l == r)
    {
        s[p] = d;
        return p;
    }
    int m = (l + r) / 2;
    ls[p] = edit(ls[u], ls[v], l, m, x, y, d);
    rs[p] = edit(rs[u], rs[v], m + 1, r, x, y, d);
    up(p);
    return p;
}
long long get(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return s[p];
    int m = (l + r) / 2;
    long long z = 0;
    if (x <= m)
        z += get(ls[p], l, m, x, y);
    if (y > m)
        z += get(rs[p], m + 1, r, x, y);
    return z;
}
int main()
{
    int n, q;
    cin >> n >> q;
    rt[0] = build(1, n);
    for (int i = 1; i <= q; ++i)
    {
        int t, v, x, y, w;
        cin >> t >> v;
        if (t == 2)
            cin >> w;
        cin >> x >> y;
        if (t == 1)
            rt[i] = edit(rt[v], 0, 1, n, x, x, y);
        if (t == 2)
            rt[i] = edit(rt[v], rt[w], 1, n, x, y, 0);
        if (t == 3)
        {
            rt[i] = rt[v];
            cout << get(rt[v], 1, n, x, y) << '\n';
        }
    }
}
