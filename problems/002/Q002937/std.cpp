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
int main()
{
    int n;
    ll a, b, l, m, s, t;
    scanf("%d%lld%lld%lld%lld", &n, &a, &b, &l, &m);
    ll g = exgcd(a, b, s, t), u = b / g, v = a / g;
    ll x = 0, y = 0, k = 0;
    bool ok = true;
    for (int i = 1; i <= n; ++i)
    {
        ll c;
        scanf("%lld", &c);
        if (c % g)
        {
            ok = false;
            continue;
        }
        ll p = (s * (c / g) % u + u) % u, r = (c - a * p) / b;
        if (r < 0)
        {
            ok = false;
            continue;
        }
        x += p;
        y += r;
        k += r / v;
    }
    ll j = max(0LL, y - m + v - 1) / v;
    if (!ok || j > k || x + j * u > l)
        puts("-1");
    else
        printf("%lld\n", x + y + j * (u - v));
}
