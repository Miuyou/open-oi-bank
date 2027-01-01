#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    ll n, m;
    cin >> n >> m;
    ll ans = 0;
    for (ll l = 1, h; l <= n && l < m; l = h + 1)
    {
        ll v = n / l;
        h = min(m - 1, n / v);
        ll t = max(l - 1, min(h, m - v));
        ans += (t - l + 1) * v + (h - t) * (2 * m - t - 1 - h) / 2;
    }
    cout << ans << '\n';
}
