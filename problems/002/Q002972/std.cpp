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
        ll n, m[3], a[3], s[4] = {};
        scanf("%lld", &n);
        for (int i = 0; i < 3; ++i)
            scanf("%lld%lld", &m[i], &a[i]);
        for (int mask = 1; mask < 8; ++mask)
        {
            ll r = 0, p = 1;
            bool ok = true;
            int k = 0;
            for (int i = 0; i < 3; ++i)
                if (mask >> i & 1)
                {
                    ++k;
                    if (!join(r, p, a[i], m[i]))
                        ok = false;
                }
            if (!r)
                r = p;
            if (ok && r <= n)
                s[k] += (n - r) / p + 1;
        }
        s[2] -= 3 * s[3];
        s[1] -= 2 * s[2] + 3 * s[3];
        s[0] = n - s[1] - s[2] - s[3];
        printf("%lld %lld %lld %lld\n", s[0], s[1], s[2], s[3]);
    }
}
