#include <bits/stdc++.h>
using namespace std;
using ll = long long;
map<ll, ll> u, v;
map<pair<ll, ll>, ll> a;
int main()
{
    int n, q;
    cin >> n >> q;
    ll total = 0;
    for (int i = 1; i <= n; ++i)
    {
        ll x, y, w;
        cin >> x >> y >> w;
        u[x + y] += w;
        v[x - y] += w;
        a[{x + y, x - y}] += w;
        total += w;
    }
    while (q--)
    {
        ll x, y;
        cin >> x >> y;
        ll p = x + y, t = x - y;
        ll d = max({p - u.begin()->first, u.rbegin()->first - p,
                    t - v.begin()->first, v.rbegin()->first - t});
        if (!d)
        {
            cout << 0 << " " << total << "\n";
            continue;
        }
        ll ans = 0;
        for (ll i : {p - d, p + d})
        {
            auto it = u.find(i);
            if (it != u.end())
                ans += it->second;
        }
        for (ll j : {t - d, t + d})
        {
            auto it = v.find(j);
            if (it != v.end())
                ans += it->second;
            for (ll i : {p - d, p + d})
            {
                auto k = a.find({i, j});
                if (k != a.end())
                    ans -= k->second;
            }
        }
        cout << d << " " << ans << "\n";
    }
}
