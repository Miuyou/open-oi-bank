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
void leftOf(ll a, ll b, ll n, ll &x, ll &y)
{
    exgcd(a, b, y, x);
    y = (y % b + b) % b;
    y += (n - y) / b * b;
    x = (a * y - 1) / b;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll a, b, n, x, y, z, w;
        scanf("%lld%lld%lld", &a, &b, &n);
        leftOf(a, b, n, x, y);
        leftOf(b - a, b, n, z, w);
        printf("%lld %lld %lld %lld\n", x, y, w - z, w);
    }
}
