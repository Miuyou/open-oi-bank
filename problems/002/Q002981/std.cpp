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
ll a[12], f[1025], m;
int tot;
ll countTo(ll x)
{
    return x / m * tot + (upper_bound(f + 1, f + tot + 1, x % m) - f - 1);
}
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    ll v = m = 2LL * n;
    int s = 0;
    for (ll i = 2; i * i <= v; ++i)
        if (v % i == 0)
        {
            a[++s] = 1;
            while (v % i == 0)
                v /= i, a[s] *= i;
        }
    if (v > 1)
        a[++s] = v;
    for (int mask = 0; mask < (1 << s); ++mask)
    {
        ll u = 1;
        for (int i = 1; i <= s; ++i)
            if (mask >> (i - 1) & 1)
                u *= a[i];
        ll d = m / u;
        f[++tot] = d == 1 ? 0 : u * (d - inv(u, d));
    }
    sort(f + 1, f + tot + 1);
    while (q--)
    {
        ll l, r;
        scanf("%lld%lld", &l, &r);
        printf("%lld\n", countTo(r) - countTo(l - 1));
    }
}
