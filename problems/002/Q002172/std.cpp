#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128;
ll solve(ll a, ll b, ll c, ll e)
{
    ll p = a + b + c;
    if (2 * max({a, b, c}) >= p)
        return 0;
    i128 v = (i128)p * (p - 2 * a) * (p - 2 * b) * (p - 2 * c);
    ll l = 0, r = max({a, b, c});
    while (l < r)
    {
        ll m = (l + r + 1) / 2;
        if ((i128)4 * (m + e) * (m + e) * p * p <= v)
            l = m;
        else
            r = m - 1;
    }
    return l;
}
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        ll a, b, c, e;
        scanf("%lld%lld%lld%lld", &a, &b, &c, &e);
        printf("%lld\n", solve(a, b, c, e));
    }
}
