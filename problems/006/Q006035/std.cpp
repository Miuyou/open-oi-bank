#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long m)
{
    long long z = 1 % m;
    for (a %= m; b; b >>= 1)
    {
        if (b & 1)
            z = z * a % m;
        a = a * a % m;
    }
    return z;
}
const int mod = 998244353;
long long f[200010], g[200010];
long long C(int n, int k)
{
    return f[n] * g[k] % mod * g[n - k] % mod;
}
int main()
{
    long long n;
    int m, k;
    cin >> n >> m >> k;
    f[0] = 1;
    for (int i = 1; i <= m; ++i)
        f[i] = f[i - 1] * i % mod;
    g[m] = power(f[m], mod - 2, mod);
    for (int i = m; i; --i)
        g[i - 1] = g[i] * i % mod;
    long long z = 0;
    for (int i = 0; i <= k; ++i)
    {
        long long w = C(k, i) * power(k - i, n, mod) % mod;
        z += (i & 1) ? -w : w;
    }
    cout << (z % mod + mod) * C(m, k) % mod;
}
