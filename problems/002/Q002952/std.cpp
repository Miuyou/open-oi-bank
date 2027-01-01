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
        ll m, n, h, a, d;
        scanf("%lld%lld%lld%lld%lld", &m, &n, &h, &a, &d);
        ll x = h, y = h - 1;
        if (x % 2 == 0)
            x /= 2;
        else
            y /= 2;
        ll t = (x % m) * (y % m) % m;
        ll u = h % m * d % m, v = -(h % m * a % m + t * d % m);
        ll r, k;
        if (!solve(u, v, m, r, k) || r > n - h)
            puts("0 -1");
        else
            printf("%lld %lld\n", (n - h - r) / k + 1, r);
    }
}
