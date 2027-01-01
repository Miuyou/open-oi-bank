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
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll a, b, c, x, y;
        scanf("%lld%lld%lld", &a, &b, &c);
        ll g = exgcd(a, b, x, y);
        if (c % g)
        {
            puts("None");
            continue;
        }
        ll u = b / g, v = a / g;
        x = (x * (c / g) % u + u) % u;
        y = (c - a * x) / b;
        ll h = (v * y - u * x) / (u * u + v * v);
        ll bx = 0, by = 0, ans = LLONG_MAX;
        for (ll i = h - 1; i <= h + 1; ++i)
        {
            ll p = x + i * u, r = y - i * v;
            ll d = p * p + r * r;
            if (d < ans)
                ans = d, bx = p, by = r;
        }
        printf("%lld %lld %lld\n", bx, by, ans);
    }
}
