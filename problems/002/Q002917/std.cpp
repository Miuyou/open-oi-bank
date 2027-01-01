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
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll a, b, x, y;
        scanf("%lld%lld", &a, &b);
        ll g = exgcd(a, b, x, y), m = b / g;
        x = (x % m + m) % m;
        y = (g - a * x) / b;
        printf("%lld %lld %lld\n", g, x, y);
    }
}
