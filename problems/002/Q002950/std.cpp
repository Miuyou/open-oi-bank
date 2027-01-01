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
    scanf("%d", &q);
    while (q--)
    {
        ll n, m, a, b, u, v, d;
        scanf("%lld%lld%lld%lld%lld%lld%lld", &n, &m, &a, &b, &u, &v, &d);
        ll best = n + 1, cnt = 0;
        int k = (d == 0 || 2 * d == m) ? 1 : 2;
        for (int i = 0; i < k; ++i)
        {
            ll x, h;
            if (!solve(u - v, b - a + (i ? -d : d), m, x, h))
                continue;
            if (!x)
                x = h;
            if (x > n)
                continue;
            best = min(best, x);
            cnt += (n - x) / h + 1;
        }
        printf("%lld %lld\n", cnt ? best : -1, cnt);
    }
}
