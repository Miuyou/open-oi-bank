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
long long f[1000010], w[500010];
int main()
{
    int n, q;
    cin >> n >> q;
    init(n);
    f[0] = w[0] = 1;
    for (int i = 3; i <= n; ++i)
        f[i] = (i - 1) * (f[i - 1] + (i - 2) * f[i - 3] % mod) % mod;
    for (int i = 1; i <= n / 2; ++i)
        w[i] = w[i - 1] * ((mod + 1) / 2) % mod;
    while (q--)
    {
        int k;
        scanf("%d", &k);
        int r = n - 2 * k;
        long long t = fac[n] * inv[r] % mod * inv[k] % mod * w[k] % mod;
        printf("%lld\n", t * f[r] % mod);
    }
}
