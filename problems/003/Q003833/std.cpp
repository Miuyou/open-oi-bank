#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll sum(ll t, ll m)
{
    ll ans = 0;
    for (ll l = 1, h; l <= m && l <= t; l = h + 1)
    {
        ll v = t / l;
        h = min(m, t / v);
        ans += v * (h - l + 1);
    }
    return ans;
}
int main()
{
    ll n, m;
    cin >> n >> m;
    cout << sum(n * 2, m) - sum(n, m) << '\n';
}
