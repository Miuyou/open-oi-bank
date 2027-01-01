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
    long long a, b, c, x, y;
    cin >> a >> b >> c;
    long long d = exgcd(a, b, x, y);
    if (c % d)
    {
        cout << -1;
        return 0;
    }
    x *= c / d;
    y *= c / d;
    a /= d;
    b /= d;
    long long l = 0, r = max(abs(x), abs(y));
    while (l < r)
    {
        long long m = (l + r) / 2;
        long long u = max(ceil_div(-m - x, b), ceil_div(y - m, a));
        long long v = min(floor_div(m - x, b), floor_div(y + m, a));
        if (u <= v)
            r = m;
        else
            l = m + 1;
    }
    cout << l;
}
