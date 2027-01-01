#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
struct node
{
    long long sum;
    int l, r, c;
} t[19 * N];
int a[N], v[N], root[N], tot;
int add(int p, int l, int r, int x)
{
    int u = ++tot;
    t[u] = t[p];
    t[u].sum += v[x];
    ++t[u].c;
    if (l == r)
        return u;
    int mid = (l + r) / 2;
    if (x <= mid)
        t[u].l = add(t[p].l, l, mid, x);
    else
        t[u].r = add(t[p].r, mid + 1, r, x);
    return u;
}
long long small(int u, int p, int l, int r, int h)
{
    if (!h)
        return 0;
    if (l == r)
        return 1LL * h * v[l];
    int x = t[u].l, y = t[p].l, c = t[x].c - t[y].c;
    int mid = (l + r) / 2;
    if (h <= c)
        return small(x, y, l, mid, h);
    return t[x].sum - t[y].sum + small(t[u].r, t[p].r, mid + 1, r, h - c);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        v[i] = a[i];
    }
    sort(v + 1, v + n + 1);
    int d = unique(v + 1, v + n + 1) - v - 1;
    for (int i = 1; i <= n; ++i)
    {
        int x = lower_bound(v + 1, v + d + 1, a[i]) - v;
        root[i] = add(root[i - 1], 1, d, x);
    }
    long long s = 0;
    while (q--)
    {
        int x, y, z;
        cin >> x >> y >> z;
        int l = (x + s) % n + 1, r = (y + s) % n + 1;
        if (l > r)
            swap(l, r);
        int m = r - l + 1, k = (z + s) % (m / 2 + 1);
        int u = root[r], p = root[l - 1];
        s = t[u].sum - t[p].sum - small(u, p, 1, d, m - k) - small(u, p, 1, d, k);
        cout << s << "\n";
    }
}
