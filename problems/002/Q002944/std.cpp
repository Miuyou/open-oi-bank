#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll exgcd(ll a, ll b, ll &x, ll &y)
{
    if (!b)
    {
        x = 1;
        y = 0;
        return a;
    }
    ll g = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}
ll inv(ll a, ll m)
{
    ll x, y;
    a = (a % m + m) % m;
    if (exgcd(a, m, x, y) != 1)
        return -1;
    return (x % m + m) % m;
}
int main()
{
    int n, p, e = 0;
    ll r = 1;
    scanf("%d%d", &n, &p);
    for (int i = 1; i <= n; ++i)
    {
        int a, k = 0;
        scanf("%d", &a);
        while (a % p == 0)
            a /= p, ++k;
        if (i & 1)
            e += k, r = r * a % p;
        else
            e -= k, r = r * inv(a, p) % p;
        ll ans = e < 0 ? -1 : e > 0 ? 0
                                    : r;
        printf("%lld%c", ans, i == n ? '\n' : ' ');
    }
}
