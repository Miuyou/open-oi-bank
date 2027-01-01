#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll triangle(ll t)
{
    if (t < 0)
        return 0;
    return (t + 1) * (t + 2) / 2;
}
ll countpair(ll k, ll b, ll q, ll h)
{
    if (h < 2 * b)
        return 0;
    ll t = (h - 2 * b) / q;
    ll cnt = triangle(t) - 2 * triangle(t - k) + triangle(t - 2 * k);
    cnt -= min(k, t / 2 + 1);
    return cnt / 2;
}
int main()
{
    ll n, L, R;
    cin >> n >> L >> R;
    ll ans = 0;
    for (ll l = 1, r; l <= n; l = r + 1)
    {
        ll q = n / l;
        r = n / q;
        ll k = r - l + 1, b = n - q * r;
        ans += countpair(k, b, q, R) - countpair(k, b, q, L - 1);
    }
    cout << ans;
}
