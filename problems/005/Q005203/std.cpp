#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
struct node
{
    int x, l, r, v;
    bool operator<(const node &b) const
    {
        return x < b.x;
    }
} a[N];
int y[N], c[N * 4], f[N * 4], g[N * 4];
void add(int x, int l, int r, int L, int R, int v)
{
    if (L <= l && r <= R)
        c[x] += v;
    else
    {
        int mid = (l + r) / 2;
        if (L <= mid)
            add(x * 2, l, mid, L, R, v);
        if (R > mid)
            add(x * 2 + 1, mid + 1, r, L, R, v);
    }
    int len = y[r + 1] - y[l];
    int u = l == r ? 0 : f[x * 2] + f[x * 2 + 1];
    f[x] = c[x] ? len : u;
    if (c[x] >= 2)
        g[x] = len;
    else if (c[x])
        g[x] = u;
    else
        g[x] = l == r ? 0 : g[x * 2] + g[x * 2 + 1];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int l, r, b, t;
        scanf("%d%d%d%d", &l, &b, &r, &t);
        a[i] = {l, b, t, 1};
        a[i + n] = {r, b, t, -1};
        y[i] = b;
        y[i + n] = t;
    }
    n *= 2;
    sort(a + 1, a + n + 1);
    sort(y + 1, y + n + 1);
    int m = unique(y + 1, y + n + 1) - y - 1;
    long long ans = 0, sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long d = a[i].x - a[i - 1].x;
        ans += d * f[1];
        sum += d * g[1];
        int l = lower_bound(y + 1, y + m + 1, a[i].l) - y;
        int r = lower_bound(y + 1, y + m + 1, a[i].r) - y;
        add(1, 1, m - 1, l, r - 1, a[i].v);
    }
    cout << ans << " " << sum;
}
