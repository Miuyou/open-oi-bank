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
long long p[1000010];
int main()
{
    int n, k;
    cin >> n >> k;
    p[0] = 1;
    for (int i = 1; i <= n; ++i)
        p[i] = p[i - 1] * k % mod;
    long long ans = 0;
    for (int i = 0; i < n; ++i)
        ans += p[gcd(n, i)];
    if (n % 2)
        ans += n * p[(n + 1) / 2];
    else
        ans += n / 2 * (p[n / 2] + p[n / 2 + 1]);
    cout << ans % mod * power(2 * n, mod - 2) % mod;
}
