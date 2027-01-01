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
bool first(ll a, ll b, ll c, ll &x, ll &y, ll &u, ll &v)
{
    ll g = exgcd(a, b, x, y);
    if (c % g)
        return false;
    u = b / g;
    v = a / g;
    x = (x * (c / g) % u + u) % u;
    y = (c - a * x) / b;
    return y >= 0;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll a, b, c, k, x, y, u, v;
        scanf("%lld%lld%lld%lld", &a, &b, &c, &k);
        if (c < a + b || !first(a, b, c - a - b, x, y, u, v))
        {
            puts("0 -1 -1");
            continue;
        }
        ll cnt = y / v + 1;
        if (k > cnt)
            printf("%lld -1 -1\n", cnt);
        else
            printf("%lld %lld %lld\n", cnt, x + (k - 1) * u + 1, y - (k - 1) * v + 1);
    }
}
