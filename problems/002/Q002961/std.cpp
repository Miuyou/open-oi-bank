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
    int n;
    ll m, r = 0, d = 1;
    scanf("%d%lld", &n, &m);
    bool ok = true;
    while (n--)
    {
        ll a, b, x, h;
        scanf("%lld%lld", &a, &b);
        if (!ok || !solve(a * d, b - a * r, m, x, h))
        {
            ok = false;
            puts("0 -1");
            continue;
        }
        r += d * x;
        d *= h;
        printf("%lld %lld\n", m / d, r);
    }
}
