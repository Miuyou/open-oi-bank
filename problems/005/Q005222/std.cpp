#include <bits/stdc++.h>
using namespace std;
const int N = 100010, M = 3800010;
int ls[M], rs[M], cnt[M], rt[N], tot;
long long s[M];
void up(int p)
{
    cnt[p] = cnt[ls[p]] + cnt[rs[p]];
    s[p] = s[ls[p]] + s[rs[p]];
}
void add(int &p, int l, int r, int x)
{
    if (!p)
        p = ++tot;
    ++cnt[p];
    s[p] += x;
    if (l == r)
        return;
    int m = (l + r) / 2;
    if (x <= m)
        add(ls[p], l, m, x);
    else
        add(rs[p], m + 1, r, x);
}
int cut(int &p, int l, int r, int k)
{
    if (!k)
        return 0;
    if (k >= cnt[p])
    {
        int x = p;
        p = 0;
        return x;
    }
    int x = ++tot;
    if (l == r)
    {
        cnt[x] = k;
        s[x] = 1LL * k * l;
        cnt[p] -= k;
        s[p] -= s[x];
        return x;
    }
    int m = (l + r) / 2, d = min(k, cnt[ls[p]]);
    ls[x] = cut(ls[p], l, m, d);
    rs[x] = cut(rs[p], m + 1, r, k - d);
    up(p);
    up(x);
    return x;
}
int merge(int p, int x)
{
    if (!p || !x)
        return p + x;
    cnt[p] += cnt[x];
    s[p] += s[x];
    ls[p] = merge(ls[p], ls[x]);
    rs[p] = merge(rs[p], rs[x]);
    return p;
}
long long query(int p, int l, int r, int k)
{
    if (k >= cnt[p])
        return s[p];
    if (l == r)
        return 1LL * k * l;
    int m = (l + r) / 2, d = cnt[rs[p]];
    if (k <= d)
        return query(rs[p], m + 1, r, k);
    return s[rs[p]] + query(ls[p], l, m, k - d);
}
int main()
{
    int n, q, m = 1;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        add(rt[1], 1, n, x);
    }
    while (q--)
    {
        int t, x, y;
        cin >> t >> x >> y;
        if (t == 1)
            rt[++m] = cut(rt[x], 1, n, y);
        if (t == 2)
        {
            rt[x] = merge(rt[x], rt[y]);
            rt[y] = 0;
        }
        if (t == 3)
            cout << query(rt[x], 1, n, y) << '\n';
    }
}
