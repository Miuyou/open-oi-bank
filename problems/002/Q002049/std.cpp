#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll countSum(ll u, ll v, ll s)
{
    ll lo = max(0LL, s - v + 1), hi = min(u - 1, s);
    return max(0LL, hi - lo + 1);
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll a, b, c, d, m, t;
        scanf("%lld%lld%lld%lld%lld%lld", &a, &b, &c, &d, &m, &t);
        ll r = ((t - a - c) % m + m) % m;
        ll x = b - a + 1, y = d - c + 1, u = x % m, v = y % m;
        ll ans = x / m * y + u * (y / m) + countSum(u, v, r) + countSum(u, v, r + m);
        printf("%lld\n", ans);
    }
}
