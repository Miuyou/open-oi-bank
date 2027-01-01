#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
long long t, l[N], r[N], a[N], b[N];
bool check(long long d)
{
    long long x = l[1], y = r[1], L = x, R = y, p = 0, q = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long u = a[i] + d, v = b[i] - d;
        if (u > v)
            return false;
        p += u;
        q += v;
        L += u;
        R += v;
        if (i == n)
            break;
        L = max(L, l[i + 1]);
        R = min(R, r[i + 1]);
        if (L > R)
            return false;
        x = max(x, L - q);
        y = min(y, R - p);
        if (x > y)
            return false;
    }
    return p <= t && t <= q && max(x, L - t) <= min(y, R - t);
}
int main()
{
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i] >> a[i] >> b[i];
    if (!check(0))
    {
        cout << -1;
        return 0;
    }
    long long x = 0, y = t;
    while (x < y)
    {
        long long mid = (x + y + 1) / 2;
        if (check(mid))
            x = mid;
        else
            y = mid - 1;
    }
    cout << x;
}
