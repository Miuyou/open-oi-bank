#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long power(long long a, int b)
{
    long long s = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            s = s * a % mod;
    return s;
}
const int N = 200010;
long long fac[N], inv[N];
void init(int n)
{
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i; --i)
        inv[i - 1] = inv[i] * i % mod;
}
long long C(int n, int m)
{
    if (m < 0 || m > n)
        return 0;
    return fac[n] * inv[m] % mod * inv[n - m] % mod;
}
int d[N];
long long f[N];
int main()
{
    int n, k, m = 0;
    cin >> n >> k;
    init(n);
    for (int i = 1; i <= n; ++i)
    {
        if (n % i)
            continue;
        d[++m] = i;
        long long x = 1LL * k * i;
        if (x % n == 0)
        {
            int t = x / n;
            if (!t)
                f[i] = 1;
            else if (2 * t <= i)
                f[i] = (C(i - t, t) + C(i - t - 1, t - 1)) % mod;
        }
        for (int j = 1; j < m; ++j)
            if (i % d[j] == 0)
                f[i] = (f[i] - f[d[j]] + mod) % mod;
    }
    cout << f[n];
}
