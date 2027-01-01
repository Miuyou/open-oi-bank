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
    long long a, b, x, y, k, u, v;
    cin >> a >> b >> x >> y >> k;
    long long d = exgcd(a, b, u, v);
    if (k % d)
    {
        cout << "0 -1";
        return 0;
    }
    a /= d;
    b /= d;
    k /= d;
    u = (u * (k % b) % b + b) % b;
    if (a * u > k)
    {
        cout << "0 -1";
        return 0;
    }
    v = (k - a * u) / b;
    long long t = v / a;
    cout << t + 1 << " " << min(u * x + v * y, (u + b * t) * x + (v - a * t) * y);
}
