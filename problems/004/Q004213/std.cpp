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
long long f[1000010];
int main()
{
    int n, k;
    cin >> n >> k;
    long long a = k, b = 0;
    for (int i = 1; i <= n; ++i)
    {
        f[i] = b;
        long long t = ((k - 1) * a + (k - 2) * b) % mod;
        a = b;
        b = t;
    }
    long long ans = 0;
    for (int i = 0; i < n; ++i)
        ans += f[gcd(n, i)];
    ans %= mod;
    if (n % 2 == 0)
        ans = (ans + 1LL * (n / 2) * k % mod * power(k - 1, n / 2)) % mod;
    cout << ans * power(2 * n, mod - 2) % mod << "\n";
}
