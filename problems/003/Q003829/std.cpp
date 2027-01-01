#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll sum(ll n, ll m)
{
    ll ans = 0;
    for (ll l = 1, h; l <= m && l <= n; l = h + 1)
    {
        ll v = n / l;
        h = min(m, n / v);
        ans += (h - l + 1) * v;
    }
    return ans;
}
int main()
{
    ll a, b, m;
    cin >> a >> b >> m;
    cout << sum(a + b, m) - sum(a, m) - sum(b, m) << '\n';
}
