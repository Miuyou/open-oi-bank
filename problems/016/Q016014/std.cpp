#include <bits/stdc++.h>
using namespace std;
using ll = long long;
map<ll, int> f, g;
map<pair<ll, ll>, int> both;
int main()
{
    int n;
    ll m, v, ans = 0;
    cin >> n >> m >> v;
    for (int i = 1; i <= n; ++i)
    {
        ll t, x;
        cin >> t >> x;
        ll u = (x - v * t) % m, w = (x + v * t) % m;
        if (u < 0)
            u += m;
        ans += f[u] + g[w] - both[{u, w}];
        ++f[u];
        ++g[w];
        ++both[{u, w}];
    }
    cout << ans;
}
