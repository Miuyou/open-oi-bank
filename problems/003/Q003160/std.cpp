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
    int n, m, k;
    cin >> n >> m >> k;
    init(n);
    long long ans = 0, p = 1;
    for (int i = 0; i <= m; ++i)
    {
        if (i >= k)
        {
            long long x = p * fac[n - 2 * i] % mod * C(m - k, i - k) % mod;
            if ((i - k) % 2)
                ans = (ans - x + mod) % mod;
            else
                ans = (ans + x) % mod;
        }
        p = p * (n - 2 * i) % mod;
    }
    cout << ans * C(m, k) % mod * power(n, mod - 2) % mod << "\n";
}
