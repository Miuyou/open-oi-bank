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
bool append(ll a, ll b, ll m, ll &r, ll &d)
{
    ll x, h;
    if (!solve(a * d, b - a * r, m, x, h))
        return false;
    r += d * x;
    d *= h;
    return true;
}
int main()
{
    int n, ans = 1;
    ll m, r = 0, d = 1;
    scanf("%d%lld", &n, &m);
    for (int i = 1; i <= n; ++i)
    {
        ll a, b;
        scanf("%lld%lld", &a, &b);
        if (append(a, b, m, r, d))
            continue;
        ++ans;
        r = 0;
        d = 1;
        if (!append(a, b, m, r, d))
        {
            puts("-1");
            return 0;
        }
    }
    printf("%d\n", ans);
}
