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
ll countRange(ll l, ll h, ll r, ll d)
{
    if (l > h)
        return 0;
    ll x = l + ((r - l) % d + d) % d;
    return x > h ? 0 : (h - x) / d + 1;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll a, b, s, t, m, r, d;
        scanf("%lld%lld%lld%lld%lld", &a, &b, &s, &t, &m);
        if (!solve(a - b, t - b * s, m, r, d))
        {
            puts("0");
            continue;
        }
        ll ans = countRange(s + 1, (m + s - 1) / 2, r, d);
        if (s)
            ans += countRange(0, (s - 1) / 2, r, d);
        printf("%lld\n", ans);
    }
}
