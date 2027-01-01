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
int a[N], b[N];
int kth(int p, int q, int l, int r, int k)
{
    if (l == r)
        return b[l];
    int mid = (l + r) / 2;
    int c = cnt[rs[q]] - cnt[rs[p]];
    if (k <= c)
        return kth(rs[p], rs[q], mid + 1, r, k);
    return kth(ls[p], ls[q], l, mid, k - c);
}
int main()
{
    int n, q;
    long long s = 0;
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
        int v = lower_bound(b + 1, b + m + 1, a[i]) - b;
        root[i] = insert(root[i - 1], 1, m, v);
    }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        int l = (x + s) % n + 1, r = (y + s) % n + 1;
        if (l > r)
            swap(l, r);
        s = 0;
        long long u = 0, v = 0;
        for (int i = 1; i <= min(45, r - l + 1); ++i)
        {
            int w = kth(root[l - 1], root[r], 1, m, i);
            if (i >= 3 && v + w > u)
            {
                s = u + v + w;
                break;
            }
            u = v;
            v = w;
        }
        printf("%lld\n", s);
    }
}
