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
        ll a, b, c, x, y, u, v;
        scanf("%lld%lld%lld", &a, &b, &c);
        if (!first(a, b, c, x, y, u, v))
        {
            puts("-1 -1");
            continue;
        }
        ll k = min(max(0LL, y - x) / (u + v), y / v);
        x += k * u;
        y -= k * v;
        if (y >= v && abs(x + u - y + v) < abs(x - y))
            x += u, y -= v;
        printf("%lld %lld\n", x, y);
    }
}
