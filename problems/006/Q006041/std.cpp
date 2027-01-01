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
    long long n, a, b, c;
    cin >> n >> a >> b >> c;
    a = abs(a);
    b = abs(b);
    if (!a || !b)
    {
        long long k = a + b;
        if (!k)
            cout << (c ? 0 : (2 * n + 1) * (2 * n + 1));
        else
            cout << (!(c % k) && abs(c / k) <= n ? 2 * n + 1 : 0);
        return 0;
    }
    long long x, y, d = exgcd(a, b, x, y);
    if (c % d)
    {
        cout << 0;
        return 0;
    }
    x *= c / d;
    y *= c / d;
    a /= d;
    b /= d;
    long long l = max(ceil_div(-n - x, b), ceil_div(y - n, a));
    long long r = min(floor_div(n - x, b), floor_div(n + y, a));
    cout << max(0LL, r - l + 1);
}
