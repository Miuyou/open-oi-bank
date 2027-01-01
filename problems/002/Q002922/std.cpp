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
    ll a, b, c, x, y, u, v;
    int n, m;
    scanf("%lld%lld%lld%d%d", &a, &b, &c, &n, &m);
    set<ll> ban;
    for (int i = 1; i <= n; ++i)
    {
        ll z;
        scanf("%lld", &z);
        if (c >= a * z && (c - a * z) % b == 0)
            ban.insert(z);
    }
    for (int i = 1; i <= m; ++i)
    {
        ll z;
        scanf("%lld", &z);
        if (c >= b * z && (c - b * z) % a == 0)
            ban.insert((c - b * z) / a);
    }
    if (!first(a, b, c, x, y, u, v))
        puts("0");
    else
        printf("%lld\n", y / v + 1 - (ll)ban.size());
}
