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
const int N = 200005;
ll p[N];
map<pair<ll, ll>, int> pos;
int main()
{
    int n, q;
    ll m;
    scanf("%d%lld%d", &n, &m, &q);
    for (int i = 1; i <= n; ++i)
    {
        ll a;
        scanf("%lld", &a);
        p[i] = ((p[i - 1] + a) % m + m) % m;
    }
    ll g = gcd(p[n], m), h = m / g;
    ll u = h == 1 ? 0 : inv(p[n] / g, h);
    for (int i = 1; i <= n; ++i)
        pos.emplace(make_pair(p[i] % g, p[i] / g * u % h), i);
    while (q--)
    {
        ll t;
        scanf("%lld", &t);
        ll r = t % g, z = t / g * u % h;
        auto it = pos.upper_bound({r, z});
        if (it == pos.begin() || prev(it)->first.first != r)
            it = pos.upper_bound({r, h});
        if (it == pos.begin() || prev(it)->first.first != r)
        {
            puts("-1");
            continue;
        }
        --it;
        ll k = (z - it->first.second + h) % h;
        printf("%lld\n", k * n + it->second);
    }
}
