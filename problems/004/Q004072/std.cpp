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
long long fac[N], inv[N], a[N], b[N], s[N * 2];
int main()
{
    int n, k, q;
    cin >> n >> k >> q;
    int m = n - 2;
    a[0] = b[0] = fac[0] = 1;
    for (int i = 1; i <= m; ++i)
    {
        a[i] = a[i - 1] * k % mod;
        b[i] = b[i - 1] * (n - k) % mod;
        fac[i] = fac[i - 1] * i % mod;
    }
    inv[m] = power(fac[m], mod - 2);
    for (int i = m; i >= 1; --i)
        inv[i - 1] = inv[i] * i % mod;
    for (int j = 0; j <= m; ++j)
    {
        long long c = fac[m] * inv[j] % mod * inv[m - j] % mod;
        s[k + j + 1] = c * a[j] % mod * b[m - j] % mod;
    }
    for (int i = 1; i <= 2 * n - 1; ++i)
        s[i] = (s[i] + s[i - 1]) % mod;
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%lld\n", (s[r + 1] - s[l] + mod) % mod);
    }
}
