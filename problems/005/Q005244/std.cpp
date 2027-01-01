#include <bits/stdc++.h>
using namespace std;
const int N = 100010, M = N * 19;
int ls[M], rs[M], cnt[M], fa[N], rt[N], tot;
long long s[M];
int get(int x)
{
    return x == fa[x] ? x : fa[x] = get(fa[x]);
}
int build(int l, int r, int x)
{
    int p = ++tot;
    cnt[p] = 1;
    s[p] = x;
    if (l < r)
    {
        int m = (l + r) / 2;
        if (x <= m)
            ls[p] = build(l, m, x);
        else
            rs[p] = build(m + 1, r, x);
    }
    return p;
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    cnt[x] += cnt[y];
    s[x] += s[y];
    ls[x] = merge(ls[x], ls[y]);
    rs[x] = merge(rs[x], rs[y]);
    return x;
}
long long query(int p, int l, int r, int k)
{
    if (cnt[p] <= k)
        return s[p];
    if (l == r)
        return 1LL * k * l;
    int m = (l + r) / 2, x = rs[p];
    if (cnt[x] >= k)
        return query(x, m + 1, r, k);
    return s[x] + query(ls[p], l, m, k - cnt[x]);
}

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        fa[i] = i;
        rt[i] = build(1, n, x);
    }
    while (q--)
    {
        int t, x, y;
        cin >> t >> x >> y;
        x = get(x);
        if (t == 1)
        {
            y = get(y);
            if (x == y)
                continue;
            if (cnt[rt[x]] < cnt[rt[y]])
                swap(x, y);
            fa[y] = x;
            rt[x] = merge(rt[x], rt[y]);
        }
        else
            cout << query(rt[x], 1, n, y) << '\n';
    }
}
