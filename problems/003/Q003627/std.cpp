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
int kth(int p, int q, int x, int y, int l, int r, int k)
{
    if (l == r)
        return l;
    int mid = (l + r) / 2;
    int c = cnt[ls[q]] - cnt[ls[p]] + cnt[ls[y]] - cnt[ls[x]];
    if (k <= c)
        return kth(ls[p], ls[q], ls[x], ls[y], l, mid, k);
    return kth(rs[p], rs[q], rs[x], rs[y], mid + 1, r, k - c);
}
int main()
{
    int n, q, s = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        root[i] = insert(root[i - 1], 1, n, x);
    }
    while (q--)
    {
        int a, b, c, d, k;
        scanf("%d%d%d%d%d", &a, &b, &c, &d, &k);
        a = (a + s) % n + 1;
        b = (b + s) % n + 1;
        c = (c + s) % n + 1;
        d = (d + s) % n + 1;
        if (a > b)
            swap(a, b);
        if (c > d)
            swap(c, d);
        if (a > c)
        {
            swap(a, c);
            swap(b, d);
        }
        if (b >= c)
        {
            int u = min(b, d), v = max(b, d);
            b = c - 1;
            c = u + 1;
            d = v;
        }
        if (k > b - a + 1 + d - c + 1)
            s = 0;
        else
            s = kth(root[a - 1], root[b], root[c - 1], root[d], 1, n, k);
        printf("%d\n", s);
    }
}
