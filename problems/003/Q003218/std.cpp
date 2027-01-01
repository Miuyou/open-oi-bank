#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll a, h, l, r, p, q;
int cmp(ll x, ll t)
{
    ll u = (x + a) * (x + a) + h * h, v = (x - a) * (x - a) + h * h;
    ll z = u + v - t * t;
    if (z < 0)
        return -1;
    __int128 d = (__int128)z * z - (__int128)4 * u * v;
    return (d > 0) - (d < 0);
}
ll solve(ll t, bool strict)
{
    int lim = strict ? -1 : 0;
    if (cmp(0, t) > lim)
        return 0;
    ll x = 0, y = max(abs(l), abs(r));
    while (x < y)
    {
        ll m = (x + y + 1) / 2;
        if (cmp(m, t) <= lim)
            x = m;
        else
            y = m - 1;
    }
    return max(0LL, min(r, x) - max(l, -x) + 1);
}
int main()
{
    cin >> a >> h >> l >> r >> p >> q;
    cout << solve(q, false) - solve(p, true) << "\n";
}
