#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long s[N * 4], g[N * 4], a[N];
void up(int p)
{
    s[p] = s[p * 2] + s[p * 2 + 1];
    g[p] = gcd(g[p * 2], g[p * 2 + 1]);
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        s[p] = a[l] - a[l - 1];
        g[p] = abs(s[p]);
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    up(p);
}
void change(int p, int l, int r, int x, int v)
{
    if (l == r)
    {
        s[p] += v;
        g[p] = abs(s[p]);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, v);
    else
        change(p * 2 + 1, mid + 1, r, x, v);
    up(p);
}
long long sum(int p, int l, int r, int x)
{
    if (r <= x)
        return s[p];
    int mid = (l + r) / 2;
    if (x <= mid)
        return sum(p * 2, l, mid, x);
    return s[p * 2] + sum(p * 2 + 1, mid + 1, r, x);
}
long long query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return g[p];
    int mid = (l + r) / 2;
    if (y <= mid)
        return query(p * 2, l, mid, x, y);
    if (x > mid)
        return query(p * 2 + 1, mid + 1, r, x, y);
    return gcd(query(p * 2, l, mid, x, y), query(p * 2 + 1, mid + 1, r, x, y));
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
        int op, l, r, v;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 1)
        {
            scanf("%d", &v);
            change(1, 1, n, l, v);
            if (r < n)
                change(1, 1, n, r + 1, -v);
        }
        else
        {
            long long ans = abs(sum(1, 1, n, l));
            if (l < r)
                ans = gcd(ans, query(1, 1, n, l + 1, r));
            printf("%lld\n", ans);
        }
    }
}
