#include <bits/stdc++.h>
using namespace std;
const long long mod = 1000000007;
long long power(long long a, long long b)
{
    long long r = 1;
    while (b)
    {
        if (b & 1)
            r = r * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return r;
}
long long c[510], s[510], a[510];
int main()
{
    int n, k;
    cin >> n >> k;
    long long inv = power(100, mod - 2), e = 0, f = 0;
    c[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        long long t, p;
        cin >> t >> p;
        p = p * inv % mod;
        long long q = (1 - p + mod) % mod, z = t * t % mod;
        int h = k - 1;
        long long u = (t * c[h] - s[h] + mod) % mod;
        long long v = (z * c[h] % mod - 2 * t * s[h] % mod + a[h] + mod) % mod;
        e = (e + p * u) % mod;
        f = (f + p * v) % mod;
        for (int j = h; j >= 1; --j)
        {
            long long x = j == 1 ? t * c[0] % mod : s[j - 1];
            long long y = j == 1 ? z * c[0] % mod : a[j - 1];
            c[j] = (q * c[j] + p * c[j - 1]) % mod;
            s[j] = (q * s[j] + p * x) % mod;
            a[j] = (q * a[j] + p * y) % mod;
        }
        c[0] = c[0] * q % mod;
    }
    cout << (f - e * e % mod + mod) % mod;
}
