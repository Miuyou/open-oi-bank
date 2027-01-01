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
int n[200010], k[200010];
int main()
{
    int q, m = 0;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d", &n[i], &k[i]);
        m = max(m, n[i]);
    }
    init(m);
    for (int i = 1; i <= q; ++i)
    {
        long long s = 0;
        for (int j = k[i]; j <= n[i]; ++j)
        {
            long long t = C(n[i], j) * C(j, k[i]) % mod;
            if (j < n[i])
                t = t * fac[n[i] - j - 1] % mod;
            s += (j - k[i]) % 2 ? -t : t;
        }
        printf("%lld\n", (s % mod + mod) % mod);
    }
}
