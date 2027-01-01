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
    int n, first = -1;
    ll u, r = 0, p = 1;
    scanf("%d%lld", &n, &u);
    bool ok = true;
    for (int i = 1; i <= n; ++i)
    {
        ll m, a;
        scanf("%lld%lld", &m, &a);
        if (!ok)
            continue;
        if (first != -1)
        {
            if (r % m != a)
                ok = false;
            continue;
        }
        ll x, y, g = exgcd(p % m, m, x, y);
        ll b = (a - r) % m, h = m / g;
        if (b % g)
        {
            ok = false;
            continue;
        }
        ll k = (x * (b / g) % h + h) % h;
        if (k > (u - r) / p)
        {
            ok = false;
            continue;
        }
        r += p * k;
        if (h > (u - r) / p)
            first = i;
        else
            p *= h;
    }
    ll cnt = !ok ? 0 : first != -1 ? 1
                                   : (u - r) / p + 1;
    printf("%d %lld\n", first, cnt);
}
