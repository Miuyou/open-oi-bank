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
int main()
{
    int n, u, s, r;
    cin >> n >> u >> s >> r;
    int m = n - r;
    long long t = s - 1LL * r * u;
    if (t < 0 || t > 1LL * m * (u - 1))
    {
        cout << "0\n";
        return 0;
    }
    if (!m)
    {
        cout << "1\n";
        return 0;
    }
    init(n + s);
    long long ans = 0;
    for (int i = 0; i <= m && 1LL * i * u <= t; ++i)
    {
        long long v = C(m, i) * C(t - 1LL * i * u + m - 1, m - 1) % mod;
        ans += i % 2 ? -v : v;
    }
    cout << (ans % mod + mod) * C(n, r) % mod << "\n";
}
