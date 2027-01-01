#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 1 << 20, mod = 1000000007;
int c[M], f[M];
bool vis[M];
long long fac[N], inv[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++c[x];
        vis[x] = 1;
    }
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    long long b = fac[n], t = 1;
    for (int i = mod - 2; i; i >>= 1)
    {
        if (i & 1)
            t = t * b % mod;
        b = b * b % mod;
    }
    inv[n] = t;
    for (int i = n; i; --i)
        inv[i - 1] = inv[i] * i % mod;
    int lim = 1 << m;
    for (int j = 0; j < m; ++j)
    {
        for (int s = 0; s < lim; ++s)
            if (!(s >> j & 1))
                c[s] += c[s | (1 << j)];
    }
    for (int s = 0; s < lim; ++s)
        if (c[s] >= k)
            f[s] = fac[c[s]] * inv[k] % mod * inv[c[s] - k] % mod;
    for (int j = m - 1; j >= 0; --j)
    {
        for (int s = 0; s < lim; ++s)
            if (!(s >> j & 1))
                f[s] = (f[s] - f[s | (1 << j)] + mod) % mod;
    }
    int ans = 0;
    for (int s = 0; s < lim; ++s)
        if (!vis[s])
            ans = (ans + f[s]) % mod;
    cout << ans;
}
