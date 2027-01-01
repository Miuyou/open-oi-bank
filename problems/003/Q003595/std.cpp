#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct Info
{
    int len, pre, suf, best;
};
int root[N], ls[N * 18], rs[N * 18], tot;
Info tr[N * 18];
pair<int, int> a[N];
Info merge(Info x, Info y)
{
    Info z = {x.len + y.len, x.pre, y.suf, max({x.best, y.best, x.suf + y.pre})};
    if (x.pre == x.len)
        z.pre += y.pre;
    if (y.suf == y.len)
        z.suf += x.suf;
    return z;
}
Info get(int p, int len)
{
    if (!p)
        return {len, 0, 0, 0};
    return tr[p];
}
int put(int old, int l, int r, int x)
{
    int p = ++tot;
    if (l == r)
    {
        tr[p] = {1, 1, 1, 1};
        return p;
    }
    int mid = (l + r) / 2;
    ls[p] = ls[old];
    rs[p] = rs[old];
    if (x <= mid)
        ls[p] = put(ls[p], l, mid, x);
    else
        rs[p] = put(rs[p], mid + 1, r, x);
    tr[p] = merge(get(ls[p], mid - l + 1), get(rs[p], r - mid));
    return p;
}
Info query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return get(p, r - l + 1);
    int mid = (l + r) / 2;
    if (y <= mid)
        return query(ls[p], l, mid, x, y);
    if (x > mid)
        return query(rs[p], mid + 1, r, x, y);
    return merge(query(ls[p], l, mid, x, y), query(rs[p], mid + 1, r, x, y));
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i].first);
        a[i].second = i;
    }
    sort(a + 1, a + n + 1, greater<pair<int, int>>());
    for (int i = 1; i <= n; ++i)
        root[i] = put(root[i - 1], 1, n, a[i].second);
    while (q--)
    {
        int x, y, k;
        scanf("%d%d%d", &x, &y, &k);
        int l = 1, r = n;
        while (l < r)
        {
            int mid = (l + r) / 2;
            if (query(root[mid], 1, n, x, y).best >= k)
                r = mid;
            else
                l = mid + 1;
        }
        printf("%d\n", a[l].first);
    }
}
