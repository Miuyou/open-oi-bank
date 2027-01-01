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
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll a, b, c, d, m;
        scanf("%lld%lld%lld%lld%lld", &a, &b, &c, &d, &m);
        ll s = a * d + b * c, t = b * d, g = gcd(s, t);
        ll x = inv(t / g, m);
        if (x < 0)
            puts("-1");
        else
            printf("%lld\n", ((s / g % m + m) % m) * x % m);
    }
}
