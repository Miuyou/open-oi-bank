#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    ll n, m, a, b, l, h;
    cin >> n >> m >> a >> b >> l >> h;
    ll ans = 0, mn = n, mx = 0;
    for (ll r = 0; r < m && r <= n; ++r)
    {
        ll v = r * b;
        if (v > h)
            continue;
        ll lo = r == 0, hi = min((n - r) / m, (h - v) / a);
        if (v < l)
            lo = max(lo, (l - v + a - 1) / a);
        if (lo > hi)
            continue;
        ans += hi - lo + 1;
        mn = min(mn, lo * m + r);
        mx = max(mx, hi * m + r);
    }
    if (!ans)
        mn = 0;
    cout << ans << " " << mn << " " << mx;
}
