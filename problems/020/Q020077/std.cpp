#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 3010, mod = 998244353;
ll a[N], b[N], f[N * 2];
ll power(ll x, int t)
{
    ll ans = 1;
    while (t)
    {
        if (t & 1)
            ans = ans * x % mod;
        x = x * x % mod;
        t >>= 1;
    }
    return ans;
}
int main()
{
    int n, m;
    ll c;
    cin >> n >> m >> c;
    for (int i = 0; i <= n; ++i)
        cin >> a[i];
    for (int j = 0; j <= m; ++j)
        cin >> b[j];
    for (int i = 0; i <= n; ++i)
    {
        for (int j = 0; j <= m; ++j)
        {
            if (i == j)
                continue;
            ll v = a[i] * b[j] % mod * (i - j) % mod;
            f[i + j] = (f[i + j] + v + mod) % mod;
        }
    }
    f[0] = c;
    for (int s = 1; s <= n + m; ++s)
    {
        f[s] = f[s] * power(s, mod - 2) % mod;
        f[0] = (f[0] - f[s] + mod) % mod;
    }
    for (int i = 0; i <= n + m; ++i)
    {
        if (i)
            cout << " ";
        cout << f[i];
    }
    cout << "\n";
}
