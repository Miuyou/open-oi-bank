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
const int N = 4010;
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
int a[N], l[N], r[N];
long long f[N], g[N];
int main()
{
    int m, n = 0;
    cin >> m;
    for (int i = 1; i <= m; ++i)
    {
        cin >> a[i] >> l[i] >> r[i];
        n += a[i];
    }
    init(n);
    int A = (n + 1) / 2, B = n - A, s = 0;
    f[0] = 1;
    for (int i = 1; i <= m; ++i)
    {
        for (int j = 0; j <= A; ++j)
            g[j] = 0;
        for (int j = 0; j <= A; ++j)
        {
            if (!f[j])
                continue;
            for (int t = l[i]; t <= r[i] && j + t <= A; ++t)
            {
                long long z = f[j] * C(A - j, t) % mod * C(B - s + j, a[i] - t) % mod;
                g[j + t] = (g[j + t] + z) % mod;
            }
        }
        copy(g, g + A + 1, f);
        s += a[i];
    }
    cout << f[A];
}
