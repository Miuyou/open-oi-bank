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
long long w[1000010];
int main()
{
    int n;
    cin >> n;
    w[0] = 1;
    for (int i = 1; i <= n; ++i)
        w[i] = w[i - 1] * 2 % mod;
    long long ans = 0;
    for (int i = 0; i < n; ++i)
    {
        int g = gcd(i, n);
        ans += w[g];
        if (n / g % 2 == 0)
            ans += w[g];
    }
    cout << ans % mod * power(2 * n, mod - 2) % mod << "\n";
}
