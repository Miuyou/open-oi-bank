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
int f[1000010], g[1000010];
int main()
{
    int n, x, y, t;
    cin >> n >> x >> y >> t;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
        f[i] = 1LL * f[i - 1] * i % mod;
    g[n] = power(f[n], mod - 2, mod);
    for (int i = n; i; --i)
        g[i - 1] = 1LL * g[i] * i % mod;
    long long ans = 0;
    for (int i = 0; i <= n; ++i)
    {
        int v = i * x + (n - i) * y;
        bool ok = 1;
        do
        {
            if (v % 10 == t)
                ok = 0;
            v /= 10;
        } while (v);
        if (ok)
            ans = (ans + 1LL * f[n] * g[i] % mod * g[n - i]) % mod;
    }
    cout << ans;
}
