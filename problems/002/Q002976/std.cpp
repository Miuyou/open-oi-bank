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
const int N = 32770;
ll f[N], g[N];
int main()
{
    int n, q, cnt = 1;
    scanf("%d%d", &n, &q);
    ll d = 1;
    for (int i = 1; i <= n; ++i)
    {
        ll m, a, b;
        scanf("%lld%lld%lld", &m, &a, &b);
        ll u = inv(d, m);
        int len = 0;
        for (int j = 1; j <= cnt; ++j)
        {
            ll r = f[j];
            ll k = ((a - r) % m * u % m + m) % m;
            g[++len] = r + d * k;
            if (a != b)
            {
                k = ((b - r) % m * u % m + m) % m;
                g[++len] = r + d * k;
            }
        }
        cnt = len;
        copy(g + 1, g + cnt + 1, f + 1);
        d *= m;
    }
    sort(f + 1, f + cnt + 1);
    while (q--)
    {
        ll k;
        scanf("%lld", &k);
        printf("%lld\n", k <= cnt ? f[k] : -1);
    }
}
