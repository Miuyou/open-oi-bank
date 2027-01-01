#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 100000 + 10;
ll a[N], g[4 * N];
int pos[10], cnt;
void build(int p, int l, int r)
{
    if (l == r)
    {
        g[p] = a[l];
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    g[p] = gcd(g[p * 2], g[p * 2 + 1]);
}
void collect(int p, int l, int r, int x, int y, int d, int k)
{
    if (cnt > k || g[p] % d == 0)
        return;
    if (l == r)
    {
        pos[++cnt] = l;
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        collect(p * 2, l, m, x, y, d, k);
    if (y > m)
        collect(p * 2 + 1, m + 1, r, x, y, d, k);
}
void update(int p, int l, int r, int x)
{
    if (l == r)
    {
        g[p] = a[l];
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        update(p * 2, l, m, x);
    else
        update(p * 2 + 1, m + 1, r, x);
    g[p] = gcd(g[p * 2], g[p * 2 + 1]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    build(1, 1, n);
    while (q--)
    {
        int l, r, x, k;
        scanf("%d%d%d%d", &l, &r, &x, &k);
        cnt = 0;
        collect(1, 1, n, l, r, x, k);
        if (cnt > k)
        {
            puts("-1");
            continue;
        }
        ll ans = 0;
        for (int j = 1; j <= cnt; ++j)
        {
            int i = pos[j];
            ll d = x - a[i] % x;
            a[i] += d;
            ans += d;
            update(1, 1, n, i);
        }
        printf("%lld\n", ans);
    }
}
