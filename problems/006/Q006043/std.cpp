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
    long long n, a, b, c, x, y;
    cin >> n >> a >> b >> c;
    long long d = exgcd(a, b, x, y);
    if (c % d)
    {
        cout << 0;
        return 0;
    }
    a /= d;
    b /= d;
    c /= d;
    x = (x * (c % b) % b + b) % b;
    y = (c - a * x) / b;
    long long z = n - x - y;
    long long l = max(ceil_div(y - x, a + b), ceil_div(-z, a - b));
    long long r = floor_div(y - z, 2 * a - b);
    cout << max(0LL, r - l + 1);
}
