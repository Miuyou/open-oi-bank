#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010, mod = 998244353;
ll a[N], g[N];
ll power(ll x, int y)
{
    ll res = 1;
    while (y)
    {
        if (y & 1)
            res = res * x % mod;
        x = x * x % mod;
        y >>= 1;
    }
    return res;
}
int main()
{
    int n, m;
    ll t;
    cin >> n >> m >> t;
    for (int i = 1; i <= m; ++i)
    {
        char op;
        int u, v;
        cin >> op >> u;
        if (op == 'S')
        {
            cin >> v;
            a[i] = mod - 1;
        }
        else if (op == 'M')
        {
            cin >> a[i];
        }
        else
        {
            cin >> v >> a[i];
            a[i] = 1;
        }
    }
    g[m + 1] = 1;
    for (int i = m; i >= 1; --i)
        g[i] = g[i + 1] * a[i] % mod;
    map<ll, int> cnt;
    ll f = 1, ans = 0;
    for (int r = 1; r <= m; ++r)
    {
        ++cnt[f];
        if (!g[r + 1])
        {
            if (!t)
                ans += r;
        }
        else
        {
            ll need = t * power(g[r + 1], mod - 2) % mod;
            auto it = cnt.find(need);
            if (it != cnt.end())
                ans += it->second;
        }
        f = f * a[r] % mod;
    }
    cout << ans << "\n";
}
