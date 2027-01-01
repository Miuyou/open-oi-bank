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
    long long n, m, x, y, u, v, a, b;
    cin >> n >> m >> x >> y >> u >> v;
    long long l = (n - u * x) % n, r = (m - v * y) % m, d = exgcd(n, m, a, b);
    if ((r - l) % d)
    {
        cout << -1;
        return 0;
    }
    long long k = m / d, t = l + n * ((a * ((r - l) / d) % k + k) % k);
    cout << t << ' ' << ((x + u * t) / n % 2 ? n : 0) << ' ' << ((y + v * t) / m % 2 ? m : 0);
}
