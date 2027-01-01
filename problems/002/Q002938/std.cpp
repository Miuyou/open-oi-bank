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
    int qn;
    scanf("%d", &qn);
    while (qn--)
    {
        ll n, s, a, b, p, q;
        scanf("%lld%lld%lld%lld%lld%lld", &n, &s, &a, &b, &p, &q);
        ll u = b * q - p, v = p - a * q, d = p * n - q * s;
        if (!u || !v)
        {
            ll k = u ? u : -v;
            printf("%lld\n", d % k || d / k < 0 ? -1 : d / k);
            continue;
        }
        ll x, y, g = exgcd(u, v, x, y);
        if (d % g)
        {
            puts("-1");
            continue;
        }
        ll h = v / g, w = u / g;
        x = (x * (d / g) % h + h) % h;
        y = (u * x - d) / v;
        if (y < 0)
        {
            ll k = (-y + w - 1) / w;
            x += k * h;
            y += k * w;
        }
        printf("%lld\n", x + y);
    }
}
