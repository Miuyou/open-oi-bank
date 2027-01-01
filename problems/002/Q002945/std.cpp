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
        ll a, b, m, k, x, d;
        scanf("%lld%lld%lld%lld", &a, &b, &m, &k);
        if (!solve(a, b, m, x, d))
            puts("0 -1");
        else
            printf("%lld %lld\n", m / d, k <= m / d ? x + (k - 1) * d : -1);
    }
}
