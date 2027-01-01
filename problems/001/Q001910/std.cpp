#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long u, g = 0, r = 0;
    cin >> n >> u;
    bool ok = true;
    while (n--)
    {
        long long x, y;
        scanf("%lld%lld", &x, &y);
        if (x < y)
            ok = false;
        else
            g = gcd(g, x - y);
        r = max(r, y);
    }
    if (!ok)
    {
        puts("0");
        return 0;
    }
    if (!g)
    {
        cout << max(0LL, u - r);
        return 0;
    }
    int ans = 0;
    for (long long d = 1; d <= g / d; ++d)
    {
        if (g % d)
            continue;
        long long v = g / d;
        if (r < d && d <= u)
            ++ans;
        if (v != d && r < v && v <= u)
            ++ans;
    }
    cout << ans;
}
