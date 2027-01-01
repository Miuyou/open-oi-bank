#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll sum(ll l, ll r, ll a, ll d)
{
    if (l > r)
        return 0;
    return (a - d * l + a - d * r) * (r - l + 1) / 2;
}
int main()
{
    ll a, b, m;
    cin >> a >> b >> m;
    if (a < b)
        swap(a, b);
    ll ans = 0;
    for (ll l = 1, h; l <= m; l = h + 1)
    {
        ll u = a / l, v = b / l, d = u - v;
        h = m;
        if (u)
            h = min(h, a / u);
        if (v)
            h = min(h, b / v);
        ll t = d ? max(l - 1, min(h, (a - b) / d)) : h;
        ans += sum(l, t, a - b, d) - sum(t + 1, h, a - b, d);
    }
    cout << ans << '\n';
}
