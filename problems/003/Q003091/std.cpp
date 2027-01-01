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
long long f[4010], w[4010];
int main()
{
    int n, m, t = 0;
    cin >> n >> m;
    init(n);
    f[0] = 1;
    while (m--)
    {
        int a, b;
        cin >> a >> b;
        int h = min(a, b);
        if (!h)
            continue;
        for (int j = 1; j <= h; ++j)
            w[j] = C(a, j) * C(b, j) % mod * fac[j] % mod;
        for (int i = t; i >= 0; --i)
            for (int j = 1; j <= h; ++j)
                f[i + j] = (f[i + j] + f[i] * w[j]) % mod;
        t += h;
    }
    long long ans = 0;
    for (int i = 0; i <= n; ++i)
    {
        long long v = f[i] * fac[n - i] % mod;
        ans += (i % 2 ? -v : v);
    }
    cout << (ans % mod + mod) % mod << "\n";
}
