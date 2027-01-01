#include <bits/stdc++.h>
using namespace std;
using ll = long long;
bool solve(ll a, ll b, ll c, ll d, ll x, ll y)
{
    ll h = a * d - b * c, p = d * x - c * y, r = a * y - b * x;
    if (h)
        return p % h == 0 && r % h == 0;
    if (p || r)
        return false;
    if (a || c)
        return x % gcd(a, c) == 0;
    if (b || d)
        return y % gcd(b, d) == 0;
    return !x && !y;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll a, b, c, d, x, y;
        scanf("%lld%lld%lld%lld%lld%lld", &a, &b, &c, &d, &x, &y);
        puts(solve(a, b, c, d, x, y) ? "Yes" : "No");
    }
}
