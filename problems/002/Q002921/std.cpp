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
        ll a, b, t, x, y;
        scanf("%lld%lld%lld", &a, &b, &t);
        ll g = exgcd(a, b, x, y);
        if (t % g)
        {
            puts("-1 -1");
            continue;
        }
        ll u = b / g, v = a / g;
        x = (x * (t / g) % u + u) % u;
        if (!x)
            x = u;
        y = (a * x - t) / b;
        if (y <= 0)
        {
            ll k = -y / v + 1;
            x += k * u;
            y += k * v;
        }
        printf("%lld %lld\n", x, y);
    }
}
