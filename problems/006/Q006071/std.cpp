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
long long join(long long x, long long p, long long m, long long a)
{
    long long u, v;
    exgcd(p % m, m, u, v);
    long long d = ((a - x % m) * u % m + m) % m;
    return x + d * p;
}
long long m[20], a[20];
int main()
{
    int n;
    long long k, ans = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> m[i] >> a[i];
    for (int j = 0; j <= n; ++j)
    {
        long long x = 0, p = 1;
        for (int i = 1; i <= n; ++i)
            if (i != j)
            {
                x = join(x, p, m[i], a[i]);
                p *= m[i];
            }
        if (x <= k)
            ans += ((k - x) / p + 1) * (j ? 1 : 1 - n);
    }
    cout << ans;
}
