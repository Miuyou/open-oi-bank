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
int a[4010];
long long f[4010];
int main()
{
    int m, k, n = 0;
    cin >> m >> k;
    for (int i = 1; i <= m; ++i)
        cin >> a[i], n += a[i];
    init(n);
    f[0] = 1;
    int s = 0;
    for (int i = 1; i <= m; ++i)
    {
        s += a[i];
        long long x = C(s - 1, a[i]), y = C(s - 1, a[i] - 1);
        for (int j = min(i, k); j >= 1; --j)
            f[j] = (f[j] * x + f[j - 1] * y) % mod;
        f[0] = 0;
    }
    cout << f[k];
}
