#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long power(long long a, long long b)
{
    a = (a % mod + mod) % mod;
    long long s = 1;
    while (b)
    {
        if (b & 1)
            s = s * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return s;
}
vector<long long> fac, inv;
void init(int n)
{
    fac.resize(n + 1);
    inv.resize(n + 1);
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i >= 1; --i)
        inv[i - 1] = inv[i] * i % mod;
}
long long C(int n, int k)
{
    if (k < 0 || n < k)
        return 0;
    return fac[n] * inv[k] % mod * inv[n - k] % mod;
}
long long f[510], g[510];
int main()
{
    int m, k;
    cin >> m >> k;
    init(k);
    f[0] = g[0] = 1;
    for (int i = 1; i <= m; ++i)
    {
        int a;
        cin >> a;
        for (int j = k; j >= 1; --j)
            for (int t = 1; t <= min(a, j); ++t)
            {
                f[j] = (f[j] + f[j - t]) % mod;
                g[j] = (g[j] + g[j - t] * C(j, t)) % mod;
            }
    }
    cout << f[k] << " " << g[k];
}
