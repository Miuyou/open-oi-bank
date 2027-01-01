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
int main()
{
    long long n, m;
    cin >> n >> m;
    long long x = 0, y = 0;
    for (long long i = 1; i <= m; ++i)
    {
        long long a = (2 * i * (n - i) + i) % mod, b = i * (i - 1) % mod;
        long long p = i * (2 * n - i) % mod;
        long long z = (n * n + a * y + b * x) % mod * power(p, mod - 2) % mod;
        x = y;
        y = z;
    }
    cout << y;
}
