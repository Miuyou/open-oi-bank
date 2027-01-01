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
int main()
{
    long long a, b, c, m, r, x, y;
    cin >> a >> b >> c >> m >> r;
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
    y = (c - x * a) / b;
    if (c < x * a)
    {
        cout << 0;
        return 0;
    }
    long long t = y / a, v = ((b - a) % m + m) % m, z = ((r - x % m - y % m) % m + m) % m;
    d = exgcd(v, m, x, y);
    if (z % d)
    {
        cout << 0;
        return 0;
    }
    m /= d;
    x = (x * (z / d) % m + m) % m;
    cout << (x > t ? 0 : (t - x) / m + 1);
}
