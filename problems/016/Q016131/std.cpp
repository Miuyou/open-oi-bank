#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    ll n, m, a, b, l, r;
    cin >> n >> m >> a >> b >> l >> r;
    ll best = 1LL << 60, cnt = 0, first = 0;
    while (l <= r)
    {
        ll u = n / l, v = m / l, h = r;
        if (u)
            h = min(h, n / u);
        if (v)
            h = min(h, m / v);
        ll cost = abs(a * u - b * v);
        if (cost < best)
        {
            best = cost;
            cnt = h - l + 1;
            first = l;
        }
        else if (cost == best)
            cnt += h - l + 1;
        l = h + 1;
    }
    cout << best << " " << cnt << " " << first;
}
