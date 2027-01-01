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
    int n;
    ll w;
    cin >> n >> w;
    ll r = 0, d = 1, p = 1;
    for (int i = 1; i <= n; ++i)
    {
        ll m, a;
        cin >> m >> a;
        p *= m;
        if (a < 0 || m == 1)
            continue;
        ll k = ((a - r) % m * inv(d, m) % m + m) % m;
        r += d * k;
        d *= m;
    }
    ll cnt = p / d, x = cnt, y = 2 * r + p - d;
    if (x % 2 == 0)
        x /= 2;
    else
        y /= 2;
    cout << cnt << ' ' << (x % w) * (y % w) % w << '\n';
}
