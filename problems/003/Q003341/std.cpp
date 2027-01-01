#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N];
long long w[N], f[N], g[N];
int main()
{
    int n;
    long long mod;
    cin >> n >> mod;
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[i];
        f[i] %= mod;
    }
    for (int i = 2; i <= n; ++i)
    {
        cin >> p[i] >> w[i];
        w[i] %= mod;
    }
    for (int i = n; i >= 2; --i)
        f[p[i]] = (f[p[i]] + w[i] * f[i]) % mod;
    g[1] = f[1];
    for (int i = 2; i <= n; ++i)
    {
        long long s = (g[p[i]] - w[i] * f[i] % mod + mod) % mod;
        g[i] = (f[i] + w[i] * s) % mod;
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", g[i], i < n ? ' ' : '\n');
}
