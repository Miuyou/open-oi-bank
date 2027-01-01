#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    ll n, a, b, l, r;
    cin >> n >> a >> b >> l >> r;
    ll ans = LLONG_MAX, pos = 0;
    for (ll h; l <= r; l = h + 1)
    {
        ll v = (n - 1) / l, cost = a * l + b * (v + 1);
        h = v ? min(r, (n - 1) / v) : r;
        if (cost < ans)
        {
            ans = cost;
            pos = l;
        }
    }
    cout << ans << ' ' << pos << '\n';
}
