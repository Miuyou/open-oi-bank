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
        p[i] = p[i - 1] * (n - 1) % mod;
    }
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i >= 1; --i)
        inv[i - 1] = inv[i] * i % mod;
    long long r = power(n - 1, mod - 2), s = power(n - 2, mod - 2);
    while (q--)
    {
        int d, x;
        scanf("%d%d", &d, &x);
        int m = n - 1 - d;
        long long all = fac[n - 2] * inv[d - 1] % mod * inv[m] % mod * p[m] % mod;
        long long same = all * d % mod * r % mod;
        if (n == 2 || x == n - 1)
            printf("%lld\n", same);
        else
            printf("%lld\n", (all - same + mod) * s % mod);
    }
}
