#include <bits/stdc++.h>
using namespace std;
const int N = 20010;
struct point
{
    long long x, y;
} a[N], q[N];
int n, m;
long long b[N], c[N], d[N], l, r, T;
long long value(int i, int j)
{
    return (a[i + 1].x - a[i].x) * q[j].y - (a[i + 1].y - a[i].y) * q[j].x;
}
bool check(int k)
{
    l = 0;
    r = T;
    for (int i = 0; i < n; ++i)
    {
        long long z = k * d[i] - b[i];
        if (c[i] > 0)
        {
            if (z > 0)
                l = max(l, (z - 1) / c[i] + 1);
        }
        else
        {
            if (z > 0)
                return 0;
            if (c[i] < 0)
                r = min(r, (-z) / (-c[i]));
        }
        if (l > r)
            return 0;
    }
    return 1;
}
int main()
{
    int h;
    long long u, v;
    cin >> n >> m >> h >> T >> u >> v;
    for (int i = 0; i < n; ++i)
        cin >> a[i].x >> a[i].y;
    for (int i = 0; i < m; ++i)
        cin >> q[i].x >> q[i].y;
    a[n] = a[0];
    int j = 0;
    for (int t = 1; t < m; ++t)
        if (value(0, t) < value(0, j))
            j = t;
    for (int i = 0; i < n; ++i)
    {
        while (value(i, (j + 1) % m) <= value(i, j))
            j = (j + 1) % m;
        d[i] = -value(i, j);
        b[i] = a[i].x * a[i + 1].y - a[i].y * a[i + 1].x;
        c[i] = (a[i + 1].x - a[i].x) * v - (a[i + 1].y - a[i].y) * u;
    }
    int lo = 0, hi = h;
    while (lo < hi)
    {
        int mid = (lo + hi + 1) / 2;
        if (check(mid))
            lo = mid;
        else
            hi = mid - 1;
    }
    if (!lo)
        cout << "-1\n";
    else
    {
        check(lo);
        cout << lo << " " << l << " " << r - l + 1 << "\n";
    }
}
