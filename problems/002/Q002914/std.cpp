#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    int n;
    ll l, r, s = 0, g = 0;
    scanf("%d%lld%lld", &n, &l, &r);
    for (int i = 1; i <= n; ++i)
    {
        ll a, b, d;
        scanf("%lld%lld%lld", &a, &b, &d);
        s += a * b;
        g = gcd(g, a * d);
    }
    if (!g)
        printf("%d\n", l <= s && s <= r);
    else
    {
        ll x = l + ((s - l) % g + g) % g;
        printf("%lld\n", x > r ? 0 : (r - x) / g + 1);
    }
}
