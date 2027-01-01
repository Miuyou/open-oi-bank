#include <bits/stdc++.h>
using namespace std;
long long exgcd(long long a, long long b, long long &x, long long &y)
{
    if (!b)
    {
        x = 1;
        y = 0;
        return a;
    }
    long long d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}
long long floor_div(long long x, long long y)
{
    long long z = x / y;
    return z - (x % y < 0);
}
long long ceil_div(long long x, long long y)
{
    return -floor_div(-x, y);
}
int main()
{
    long long n, m, k, a, b, c, s, x, y;
    cin >> n >> m >> k >> a >> b >> c >> s;
    long long d = exgcd(b, c, x, y), ans = 0;
    b /= d;
    c /= d;
    for (int i = 0; i <= n && s >= 0; ++i, s -= a)
    {
        if (s % d)
            continue;
        long long r = s / d, u = (r % c * x % c + c) % c, v = (r - u * b) / c;
        if (u > m || v < 0)
            continue;
        long long l = max(0LL, ceil_div(v - k, b)), t = min((m - u) / c, v / b);
        if (l <= t)
            ans += t - l + 1;
    }
    cout << ans;
}
