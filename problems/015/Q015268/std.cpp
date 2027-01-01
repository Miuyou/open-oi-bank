#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
struct Node
{
    int l, r, sum;
};
Node a[N * 40];
int root[N], pre[N], last[N], tot;
int change(int p, int l, int r, int x, int v)
{
    int t = ++tot;
    a[t] = a[p];
    a[t].sum += v;
    if (l == r)
        return t;
    int m = (l + r) / 2;
    if (x <= m)
        a[t].l = change(a[p].l, l, m, x, v);
    else
        a[t].r = change(a[p].r, m + 1, r, x, v);
    return t;
}
int countpre(int p, int l, int r, int x)
{
    if (!p || x < l)
        return 0;
    if (r <= x)
        return a[p].sum;
    int m = (l + r) / 2;
    if (x <= m)
        return countpre(a[p].l, l, m, x);
    return a[a[p].l].sum + countpre(a[p].r, m + 1, r, x);
}
int kth(int p, int l, int r, int k)
{
    if (l == r)
        return l;
    int m = (l + r) / 2, s = a[a[p].l].sum;
    if (k <= s)
        return kth(a[p].l, l, m, k);
    return kth(a[p].r, m + 1, r, k - s);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        int p = root[i - 1];
        if (pre[x])
            p = change(p, 1, n, pre[x], -1);
        if (last[x])
            p = change(p, 1, n, last[x], 1);
        root[i] = p;
        pre[x] = last[x];
        last[x] = i;
    }
    while (q--)
    {
        int l, r, k;
        cin >> l >> r >> k;
        int p = root[r], s = countpre(p, 1, n, l - 1), t = a[p].sum - s;
        cout << t << " " << (k > t ? 0 : kth(p, 1, n, s + k)) << "\n";
    }
}
