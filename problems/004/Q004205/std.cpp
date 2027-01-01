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
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    long long ans = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
        {
            int x = n / gcd(n, i), y = m / gcd(m, j);
            int len = x / gcd(x, y) * y;
            ans = (ans + power(k, n * m / len)) % mod;
        }
    cout << ans * power(n * m, mod - 2) % mod << "\n";
}
