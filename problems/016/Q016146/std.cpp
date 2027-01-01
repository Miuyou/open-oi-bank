#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010, mod = 1000000007;
ll a[N], b[N], c[N], d[N], f[N], g[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> c[i] >> b[i] >> d[i];
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n / i; ++j)
        {
            int t = i * j;
            ll ways = a[i] * b[j] % mod;
            ll cost = (c[i] + i * d[j]) % mod;
            f[t] = (f[t] + ways) % mod;
            g[t] = (g[t] + ways * cost) % mod;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        f[i] = (f[i] + f[i - 1]) % mod;
        g[i] = (g[i] + g[i - 1]) % mod;
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        cout << (f[r] - f[l - 1] + mod) % mod << " " << (g[r] - g[l - 1] + mod) % mod << "\n";
    }
}
