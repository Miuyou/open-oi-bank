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
long long w[1000010], a[1000010];
int main()
{
    int n, q, u, v;
    cin >> n >> q >> u >> v;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    init(n);
    long long x = 1, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        w[i] = C(n - 1, i - 1) * x % mod;
        x = x * (v + mod) % mod;
    }
    x = 1;
    for (int i = n; i >= 1; --i)
    {
        w[i] = w[i] * x % mod;
        x = x * (u + mod) % mod;
        ans = (ans + w[i] * a[i]) % mod;
    }
    printf("%lld\n", (ans + mod) % mod);
    while (q--)
    {
        int i, y;
        scanf("%d%d", &i, &y);
        ans = (ans + (y - a[i]) * w[i]) % mod;
        a[i] = y;
        printf("%lld\n", (ans + mod) % mod);
    }
}
