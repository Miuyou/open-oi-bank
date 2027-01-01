#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long m)
{
    long long z = 1 % m;
    for (a %= m; b; b >>= 1)
    {
        if (b & 1)
            z = z * a % m;
        a = a * a % m;
    }
    return z;
}
int x[3010];
long long a[3010], f[3010], g[3010];
int main()
{
    int n, q;
    long long p;
    cin >> n >> q >> p;
    for (int i = 1; i <= n; ++i)
        cin >> x[i] >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        long long d = 1;
        for (int j = 1; j <= n; ++j)
            if (i != j)
                d = d * (x[i] - x[j] + p) % p;
        a[i] = a[i] * power(d, p - 2, p) % p;
    }
    f[0] = g[n + 1] = 1;
    while (q--)
    {
        int t;
        cin >> t;
        for (int i = 1; i <= n; ++i)
            f[i] = f[i - 1] * (t - x[i] + p) % p;
        for (int i = n; i; --i)
            g[i] = g[i + 1] * (t - x[i] + p) % p;
        long long z = 0;
        for (int i = 1; i <= n; ++i)
            z = (z + a[i] * f[i - 1] % p * g[i + 1]) % p;
        cout << z << '\n';
    }
}
