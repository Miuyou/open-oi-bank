#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll segments(ll n, ll m, ll u, ll v, ll j)
{
    return max(0LL, n + 1 - (j - 1) * u) * max(0LL, m + 1 - (j - 1) * v);
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll a, b, n, m, k;
        scanf("%lld%lld%lld%lld%lld", &a, &b, &n, &m, &k);
        ll g = gcd(a, b), u = b / g, v = a / g;
        ll ans = segments(n, m, u, v, k) - 2 * segments(n, m, u, v, k + 1) + segments(n, m, u, v, k + 2);
        printf("%lld\n", ans);
    }
}
