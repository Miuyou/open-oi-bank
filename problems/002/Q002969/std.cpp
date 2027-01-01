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
bool join(ll &r, ll &p, ll a, ll m)
{
    ll x, y, g = exgcd(p % m, m, x, y);
    ll b = (a - r) % m, d = m / g;
    if (b % g)
        return false;
    ll k = (x * (b / g) % d + d) % d;
    r += p * k;
    p *= d;
    return true;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll m, n, a, b, t;
        scanf("%lld%lld%lld%lld%lld", &m, &n, &a, &b, &t);
        if (!join(a, m, b, n))
        {
            puts("None");
            continue;
        }
        ll d = ((t - a) % m + m) % m;
        printf("%lld\n", d <= m - d ? t - d : t - d + m);
    }
}
