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
bool solve(ll a, ll b, ll m, ll &x, ll &d)
{
    a = (a % m + m) % m;
    b = (b % m + m) % m;
    ll y, g = exgcd(a, m, x, y);
    if (b % g)
        return false;
    d = m / g;
    x = (x * (b / g) % d + d) % d;
    return true;
}
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    ll r = 0, p = 1;
    bool ok = true;
    for (int i = 1; i <= n; ++i)
    {
        ll a, b, m, x, d;
        scanf("%lld%lld%lld", &a, &b, &m);
        if (!ok)
            continue;
        if (!solve(a * (p % m), b - a * (r % m), m, x, d))
            ok = false;
        else
            r += p * x, p *= d;
    }
    while (q--)
    {
        ll t;
        scanf("%lld", &t);
        if (!ok)
            puts("-1");
        else
            printf("%lld\n", t + ((r - t) % p + p) % p);
    }
}
