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
long long m[20], a[20], c[20];
int main()
{
    int n, q;
    cin >> n >> q;
    long long M = 1, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> m[i];
        M *= m[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        long long x, y, t = M / m[i];
        exgcd(t % m[i], m[i], x, y);
        c[i] = t * ((x % m[i] + m[i]) % m[i]);
    }
    while (q--)
    {
        int i, x;
        cin >> i >> x;
        ans = (ans + (__int128)(x - a[i]) * c[i]) % M;
        if (ans < 0)
            ans += M;
        a[i] = x;
        printf("%lld\n", ans);
    }
}
