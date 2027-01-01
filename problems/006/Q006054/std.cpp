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
const int mod = 998244353;
long long inv[45];
int k;
long long calc(long long p, int e)
{
    long long a[45] = {};
    a[e] = 1;
    for (int j = 1; j <= k; ++j)
    {
        long long z = 0;
        for (int i = e; i >= 0; --i)
        {
            z = (z + a[i] * inv[i + 1]) % mod;
            a[i] = z;
        }
    }
    long long z = 0;
    p %= mod;
    for (int i = e; i >= 0; --i)
        z = (z * p % mod * p + a[i]) % mod;
    return z;
}
int main()
{
    long long n, ans = 1;
    cin >> n >> k;
    for (int i = 1; i <= 42; ++i)
        inv[i] = power(i, mod - 2, mod);
    for (long long p = 2; p * p <= n; ++p)
        if (n % p == 0)
        {
            int e = 0;
            while (n % p == 0)
            {
                n /= p;
                ++e;
            }
            ans = ans * calc(p, e) % mod;
        }
    if (n > 1)
        ans = ans * calc(n, 1) % mod;
    cout << ans;
}
