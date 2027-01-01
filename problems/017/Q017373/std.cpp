#include <bits/stdc++.h>
using namespace std;
const long long mod = 1000000007;
long long power(long long a, long long b)
{
    long long r = 1;
    while (b)
    {
        if (b & 1)
            r = r * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return r;
}
long long f[4096], g[4096];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    int lim = 1 << n;
    long long inv = power(100, mod - 2);
    f[1] = 1;
    while (m--)
    {
        int u, v, p;
        cin >> u >> v >> p;
        int a = (1 << (u - 1)) | (1 << (v - 1));
        long long x = p * inv % mod, y = (100 - p) * inv % mod;
        fill(g, g + lim, 0);
        for (int s = 0; s < lim; ++s)
        {
            int t = (s & a) ? (s | a) : s;
            g[t] = (g[t] + f[s] * x) % mod;
            g[s] = (g[s] + f[s] * y) % mod;
        }
        copy(g, g + lim, f);
    }
    long long ans = 0;
    for (int s = 0; s < lim; ++s)
        if (__builtin_popcount(s) == k)
            ans = (ans + f[s]) % mod;
    cout << ans;
}
