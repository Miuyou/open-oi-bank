#include <bits/stdc++.h>
using namespace std;
using ll = long long;
map<ll, ll> d;
void add(ll l, ll r, ll w)
{
    d[l] += w;
    d[r + 1] -= w;
}
int main()
{
    int n;
    ll l, r, total = 0;
    cin >> n >> l >> r;
    d[l] = 0;
    for (int i = 1; i <= n; ++i)
    {
        char t;
        int m;
        cin >> t >> m;
        total += 8LL * m;
        ll u = 1000000000000LL, v = -1000000000000LL;
        set<ll> bad;
        for (int j = 1; j <= m; ++j)
        {
            ll x;
            cin >> x;
            u = min(u, x);
            v = max(v, x);
            if (t == 'S')
                bad.insert(x + 1);
        }
        for (int b : {1, 2, 4})
        {
            ll p = 1LL << (8 * b);
            ll a = t == 'U' ? 0 : -p / 2;
            ll c = t == 'U' ? p - 2 : p / 2 - 1;
            ll x = max(l, v - c), y = min(r, u - a);
            if (x > y)
                continue;
            add(x, y, b * m);
            for (ll z : bad)
                if (x <= z && z <= y)
                    add(z, z, -b * m);
        }
    }
    ll best = -1, pos = l, sum = 0;
    for (auto [x, w] : d)
    {
        if (x > r)
            break;
        sum += w;
        if (sum > best)
        {
            best = sum;
            pos = x;
        }
    }
    cout << total - best << " " << pos;
}
