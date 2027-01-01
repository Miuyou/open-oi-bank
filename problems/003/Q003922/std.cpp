#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, id = 0, cnt = 0;
    long long u, v, bx = 0, by = 1;
    cin >> n >> u >> v;
    for (int i = 1; i <= n; ++i)
    {
        long long a, b, c, d;
        scanf("%lld%lld%lld%lld", &a, &b, &c, &d);
        long long x = a * (d - b) - b * (c - a), y = u * (d - b) - v * (c - a), z = a * v - b * u;
        if (y)
        {
            if (y < 0)
                x = -x, y = -y, z = -z;
            if (x < 0 || z < 0 || z > y)
                continue;
        }
        else
        {
            if (z)
                continue;
            long long p = a * u + b * v, q = c * u + d * v;
            if (max(p, q) < 0)
                continue;
            x = max(0LL, min(p, q));
            y = u * u + v * v;
        }
        __int128 l = (__int128)x * by, r = (__int128)bx * y;
        if (!cnt || l < r)
            bx = x, by = y, cnt = 1, id = i;
        else if (l == r)
            ++cnt;
    }
    cout << cnt << " " << id;
}
