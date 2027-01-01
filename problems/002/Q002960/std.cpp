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
    int q;
    ll m, x, y, u, v, a, d;
    scanf("%lld%d", &m, &q);
    scanf("%lld%lld%lld%lld", &x, &y, &u, &v);
    bool ok = solve(u - x, v - y, m, a, d);
    while (q--)
    {
        ll z;
        scanf("%lld", &z);
        if (!ok)
        {
            puts("0 -1");
            continue;
        }
        ll h = gcd((z - x) * d, m);
        printf("%lld %lld\n", m / h, ((y + (z - x) * a) % h + h) % h);
    }
}
