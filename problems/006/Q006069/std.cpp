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
    long long n, x, a, m, y, b, u, v;
    cin >> n >> x >> a >> m >> y >> b;
    long long d = exgcd(n, m, u, v), k = m / d, ans = LLONG_MAX;
    int cnt = 0;
    for (long long i = x; i < x + a; ++i)
        for (long long j = y; j < y + b; ++j)
        {
            if ((j - i) % d)
                continue;
            long long t = ((j - i) / d * u % k + k) % k;
            ++cnt;
            ans = min(ans, i + n * t);
        }
    cout << (cnt ? ans : -1) << ' ' << cnt;
}
