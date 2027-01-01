#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll l1, r1, l2, r2;
ll sum(ll t)
{
    ll ans = 0;
    for (ll x = l1, h; x <= r1; x = h + 1)
    {
        ll v = t / x;
        if (v < l2)
            break;
        h = min(r1, t / v);
        ans += (h - x + 1) * (min(r2, v) - l2 + 1);
    }
    return ans;
}
int main()
{
    ll a, b;
    cin >> l1 >> r1 >> l2 >> r2 >> a >> b;
    cout << sum(b) - sum(a - 1) << '\n';
}
