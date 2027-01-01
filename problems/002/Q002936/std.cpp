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
bool first(ll a, ll b, ll c, ll &x, ll &y, ll &u, ll &v)
{
    ll g = exgcd(a, b, x, y);
    if (c % g)
        return false;
    u = b / g;
    v = a / g;
    x = (x * (c / g) % u + u) % u;
    y = (c - a * x) / b;
    return y >= 0;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll a, b, c, h, x, y, u, v;
        scanf("%lld%lld%lld%lld", &a, &b, &c, &h);
        if (!first(a, b, c, x, y, u, v))
        {
            puts("0");
            continue;
        }
        auto f = [&](ll i)
        {
            return (x + i * u) * (y - i * v);
        };
        ll l = 0, r = y / v;
        while (l < r)
        {
            ll m = (l + r) / 2;
            if (f(m) >= f(m + 1))
                r = m;
            else
                l = m + 1;
        }
        ll peak = l;
        if (f(peak) < h)
        {
            puts("0");
            continue;
        }
        l = 0;
        while (l < r)
        {
            ll m = (l + r) / 2;
            if (f(m) >= h)
                r = m;
            else
                l = m + 1;
        }
        ll start = l;
        l = peak;
        r = y / v;
        while (l < r)
        {
            ll m = (l + r + 1) / 2;
            if (f(m) >= h)
                l = m;
            else
                r = m - 1;
        }
        printf("%lld\n", l - start + 1);
    }
}
