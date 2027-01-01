#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    ll n, m, a, b;
    cin >> n >> m >> a >> b;
    if (a > n)
    {
        cout << 0 << '\n';
        return 0;
    }
    b = min(b, n);
    ll ans = 0;
    for (ll l = 1, h; l <= m; l = h + 1)
    {
        ll v = n / l;
        if (!v)
        {
            if (n <= b)
                ans += m - l + 1;
            break;
        }
        h = min(m, n / v);
        ll x = max(l, (n - b + v - 1) / v), y = min(h, (n - a) / v);
        if (x <= y)
            ans += y - x + 1;
    }
    cout << ans << '\n';
}
