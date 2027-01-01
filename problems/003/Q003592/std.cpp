#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int ls[N * 19], rs[N * 19], cnt[N * 19], root[N], tot;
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
int a[N], b[N];
pair<int, int> pre(int p, int q, int l, int r, int t)
{
    if (l >= t || cnt[p] == cnt[q])
        return {0, 0};
    if (l == r)
        return {b[l], cnt[q] - cnt[p]};
    int mid = (l + r) / 2;
    auto v = pre(rs[p], rs[q], mid + 1, r, t);
    if (v.second)
        return v;
    return pre(ls[p], ls[q], l, mid, t);
}
pair<int, int> nxt(int p, int q, int l, int r, int t)
{
    if (r < t || cnt[p] == cnt[q])
        return {0, 0};
    if (l == r)
        return {b[l], cnt[q] - cnt[p]};
    int mid = (l + r) / 2;
    auto v = nxt(ls[p], ls[q], l, mid, t);
    if (v.second)
        return v;
    return nxt(rs[p], rs[q], mid + 1, r, t);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        b[i] = a[i];
    }
    sort(b + 1, b + n + 1);
    int m = unique(b + 1, b + n + 1) - b - 1;
    for (int i = 1; i <= n; ++i)
    {
        int x = lower_bound(b + 1, b + m + 1, a[i]) - b;
        root[i] = insert(root[i - 1], 1, m, x);
    }
    while (q--)
    {
        int l, r, x;
        scanf("%d%d%d", &l, &r, &x);
        int t = lower_bound(b + 1, b + m + 1, x) - b;
        auto u = pre(root[l - 1], root[r], 1, m, t);
        auto v = nxt(root[l - 1], root[r], 1, m, t);
        if (!u.second || (v.second && v.first - x < x - u.first))
            u = v;
        printf("%d %d\n", u.first, u.second);
    }
}
