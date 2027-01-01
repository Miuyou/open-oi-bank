#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int ls[N * 19], rs[N * 19], cnt[N * 19], root[N], tot;
int a[N], b[N];
long long sum[N * 19];
int insert(int old, int l, int r, int x)
{
    int p = ++tot;
    cnt[p] = cnt[old] + 1;
    sum[p] = sum[old] + b[x];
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
int kth(int p, int q, int l, int r, int k)
{
    if (l == r)
        return l;
    int mid = (l + r) / 2;
    int c = cnt[ls[q]] - cnt[ls[p]];
    if (k <= c)
        return kth(ls[p], ls[q], l, mid, k);
    return kth(rs[p], rs[q], mid + 1, r, k - c);
}
long long cost(int p, int q, int l, int r, int x)
{
    if (l == r)
        return 0;
    int mid = (l + r) / 2;
    if (x <= mid)
    {
        int u = rs[p], v = rs[q];
        return sum[v] - sum[u] - 1LL * b[x] * (cnt[v] - cnt[u]) + cost(ls[p], ls[q], l, mid, x);
    }
    int u = ls[p], v = ls[q];
    return 1LL * b[x] * (cnt[v] - cnt[u]) - sum[v] + sum[u] + cost(rs[p], rs[q], mid + 1, r, x);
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
        int l, r;
        scanf("%d%d", &l, &r);
        int len = r - l + 1, u = root[l - 1], v = root[r];
        int x = kth(u, v, 1, m, (len + 1) / 2);
        int y = kth(u, v, 1, m, len / 2 + 1);
        printf("%d %d %lld\n", b[x], b[y], cost(u, v, 1, m, x));
    }
}
