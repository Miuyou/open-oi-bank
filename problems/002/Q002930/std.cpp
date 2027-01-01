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
        ll a, b, t, p, r, x, y;
        scanf("%lld%lld%lld%lld%lld", &a, &b, &t, &p, &r);
        ll g = exgcd(a, b, x, y);
        if (t % g)
        {
            puts("-1");
            continue;
        }
        ll u = b / g, v = a / g;
        x = (x * (t / g) % u + u) % u;
        y = (t - a * x) / b;
        ll h = y / v, ans = LLONG_MAX;
        for (ll k : {-1LL, 0LL, h - 1, h, h + 1})
            ans = min(ans, p * abs(x + k * u) + r * abs(y - k * v));
        printf("%lld\n", ans);
    }
}
