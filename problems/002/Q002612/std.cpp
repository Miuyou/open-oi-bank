#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, m, pw[N];
long long s[N * 4], a[N * 4], b[N * 4];
void up(int p, int len)
{
    s[p] = (s[p * 2] * pw[len] + s[p * 2 + 1]) % m;
}
void build(int p, int l, int r)
{
    a[p] = 1;
    if (l == r)
    {
        scanf("%lld", &s[p]);
        s[p] %= m;
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    up(p, r - mid);
}
void work(int p, int len, long long x, long long y)
{
    s[p] = (s[p] * x + (pw[len] + m - 1) % m * y) % m;
    a[p] = a[p] * x % m;
    b[p] = (b[p] * x + y) % m;
}
void change(int p, int l, int r, int x, int y, int u, int v)
{
    if (x <= l && r <= y)
    {
        work(p, r - l + 1, u, v);
        return;
    }
    int mid = (l + r) / 2;
    if (a[p] != 1 || b[p])
    {
        work(p * 2, mid - l + 1, a[p], b[p]);
        work(p * 2 + 1, r - mid, a[p], b[p]);
        a[p] = 1;
        b[p] = 0;
    }
    if (x <= mid)
        change(p * 2, l, mid, x, y, u, v);
    if (y > mid)
        change(p * 2 + 1, mid + 1, r, x, y, u, v);
    up(p, r - mid);
}
int main()
{
    int q;
    cin >> n >> q >> m;
    pw[0] = 1 % m;
    for (int i = 1; i <= n; ++i)
        pw[i] = pw[i - 1] * 2 % m;
    build(1, 1, n);
    while (q--)
    {
        int l, r, x, y;
        scanf("%d%d%d%d", &l, &r, &x, &y);
        change(1, 1, n, l, r, x, y);
        printf("%lld\n", s[1]);
    }
}
