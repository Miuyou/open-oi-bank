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
ll inv(ll a, ll m)
{
    ll x, y;
    a = (a % m + m) % m;
    if (exgcd(a, m, x, y) != 1)
        return -1;
    return (x % m + m) % m;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll m, n, a, b;
        scanf("%lld%lld%lld%lld", &m, &n, &a, &b);
        a = (a % m + m) % m;
        b = (b % n + n) % n;
        ll k = ((b - a) * inv(m, n) % n + n) % n;
        printf("%lld\n", a + m * k);
    }
}
