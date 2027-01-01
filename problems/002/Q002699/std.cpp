#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int Y = 20000;
const int N = 100000 + 10;
struct event
{
    int x, l, r, d;
    bool operator<(const event &b) const
    {
        return x < b.x;
    }
} a[2 * N];
int tag[4 * Y + 10];
ll s[4 * Y + 10], v[4 * Y + 10];
void update(int p, int l, int r, int x, int y, int d)
{
    int m = (l + r) / 2;
    if (x <= l && r <= y)
        tag[p] += d;
    else
    {
        if (x <= m)
            update(p * 2, l, m, x, y, d);
        if (y > m)
            update(p * 2 + 1, m + 1, r, x, y, d);
    }
    ll u = 0, k = 0, t = tag[p];
    if (l < r)
    {
        u = s[p * 2] + s[p * 2 + 1];
        k = v[p * 2] + v[p * 2 + 1];
    }
    s[p] = u + t * (r - l + 1);
    v[p] = k + t * u + t * (t - 1) / 2 * (r - l + 1);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x, y, u, w;
        scanf("%d%d%d%d", &x, &y, &u, &w);
        a[2 * i - 1] = {x, y + 10001, w + 10000, 1};
        a[2 * i] = {u, y + 10001, w + 10000, -1};
    }
    sort(a + 1, a + 2 * n + 1);
    ll ans = 0;
    for (int i = 1; i <= 2 * n; ++i)
    {
        ans += v[1] * (a[i].x - a[i - 1].x);
        update(1, 1, Y, a[i].l, a[i].r, a[i].d);
    }
    cout << ans;
}
