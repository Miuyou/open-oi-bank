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
vector<ll> ans;
void add(ll u, ll v)
{
    ans.push_back(v == 1 ? 0 : u * inv(u, v));
}
int main()
{
    ll b;
    cin >> b;
    ll m = b - 1;
    for (ll u = 1; u * u <= m; ++u)
        if (m % u == 0)
        {
            ll v = m / u;
            if (gcd(u, v) != 1)
                continue;
            add(u, v);
            if (u != v)
                add(v, u);
        }
    ans.push_back(m);
    sort(ans.begin(), ans.end());
    cout << ans.size() << '\n';
    for (ll s : ans)
    {
        ll x = s * (s - 1) / m;
        cout << x << ' ' << s - x << '\n';
    }
}
