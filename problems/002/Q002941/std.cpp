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
    ll b, m;
    int q;
    string s;
    cin >> b >> m >> q >> s;
    ll r = 0;
    for (char c : s)
        r = (r * 10 + c - '0') % (b * m);
    while (q--)
    {
        ll d;
        scanf("%lld", &d);
        ll g = gcd(d, r);
        ll x = inv(d / g, m);
        if (x < 0)
            puts("-1");
        else
            printf("%lld\n", r / g % m * x % m);
    }
}
