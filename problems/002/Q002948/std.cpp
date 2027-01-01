#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll countEq(ll a, ll b, ll m)
{
    ll g = gcd(a % m, m);
    return b % g ? 0 : g;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll a, b, m;
        scanf("%lld%lld%lld", &a, &b, &m);
        ll s = countEq(a - 1, -b, m);
        ll t = countEq(a * a - 1, -(a + 1) * b, m);
        printf("%lld %lld\n", s, (t - s) / 2);
    }
}
