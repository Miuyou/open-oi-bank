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
    for (int i = 2; i <= n; ++i)
    {
        long long c = (a * (k - 1) + b * (k - 2)) % mod;
        a = b;
        b = c;
        f[i] = b;
    }
    long long ans = 0;
    for (int i = 0; i < n; ++i)
        ans += f[gcd(n, i)];
    cout << ans % mod * power(n, mod - 2) % mod;
}
