#include <bits/stdc++.h>
using namespace std;
const int N = 500010, mod = 998244353;
int a[N], inv[N], f[N], s[N], t[N];
bool vis[N];
int main()
{
    int n, m = 1;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> w;
        int x = a[i], v = 1LL * x * w % mod;
        s[x] = (s[x] + v) % mod;
        t[x] = (t[x] + 1LL * v * v) % mod;
    }
    inv[1] = f[1] = 1;
    for (int i = 2; i <= m; ++i)
        f[i] = inv[i] = mod - 1LL * (mod / i) * inv[mod % i] % mod;
    for (int i = 2; i <= m; ++i)
        if (!vis[i])
        {
            for (int j = i; j <= m; j += i)
            {
                vis[j] = 1;
                f[j] = 1LL * f[j] * (mod + 1 - i) % mod;
            }
        }
    long long ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        long long x = 0, y = 0;
        for (int j = i; j <= m; j += i)
        {
            x += s[j];
            y += t[j];
        }
        x %= mod;
        ans = (ans + (x * x - y) % mod * f[i]) % mod;
    }
    cout << (ans + mod) * ((mod + 1) / 2) % mod;
}
