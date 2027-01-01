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
    long long a, b, n, m, y;
    cin >> a >> b >> n >> m >> y;
    long long u = 1, v = 0;
    for (; n; n >>= 1)
    {
        if (n & 1)
        {
            u = u * a % m;
            v = (v * a + b) % m;
        }
        b = (a * b + b) % m;
        a = a * a % m;
    }
    long long x, t, d = exgcd(u, m, x, t);
    if ((y - v) % d)
    {
        cout << "0 0";
        return 0;
    }
    long long k = m / d;
    x = (x * ((y - v) / d) % k + k) % k;
    cout << d << ' ' << x * d + (d - 1) * m / 2;
}
