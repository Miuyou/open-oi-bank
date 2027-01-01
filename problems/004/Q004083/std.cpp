#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int mod = 1000000007;
long long power(long long a, int k)
{
    long long ans = 1;
    while (k)
    {
        if (k & 1)
            ans = ans * a % mod;
        a = a * a % mod;
        k >>= 1;
    }
    return ans;
}
long long fac[N], inv[N], p[N];
int main()
{
    int n, q;
    cin >> n >> q;
    fac[0] = p[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        fac[i] = fac[i - 1] * i % mod;
        p[i] = p[i - 1] * n % mod;
    }
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i >= 1; --i)
        inv[i - 1] = inv[i] * i % mod;
    while (q--)
    {
        int k;
        scanf("%d", &k);
        long long ans = 0;
        for (int j = 0; j <= k && j <= n - 2; ++j)
        {
            long long w = fac[k] * inv[j] % mod * inv[k - j] % mod;
            w = w * fac[n - 2] % mod * inv[n - 2 - j] % mod;
            ans += w * p[n - 2 - j] % mod;
        }
        printf("%lld\n", ans % mod);
    }
}
