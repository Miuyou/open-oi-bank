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
long long solve(long long a, long long b, long long &m)
{
    long long x, y, d = exgcd(a, m, x, y);
    if (b % d)
        return -1;
    m /= d;
    return (x * (b / d) % m + m) % m;
}
int main()
{
    long long n, a, b, m, c, d;
    cin >> n >> a >> b >> m >> c >> d;
    long long x = solve(a, b, n), y = solve(c, d, m);
    if (x < 0 || y < 0)
    {
        cout << "-1 0";
        return 0;
    }
    long long z = solve(n, y - x, m);
    if (z < 0)
        cout << "-1 0";
    else
        cout << x + z * n << ' ' << n * m;
}
