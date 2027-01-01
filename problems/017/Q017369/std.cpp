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
    long long n, k;
    cin >> n >> k;
    long long first = 0, s = 0, t = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        x = (x + mod) % mod;
        if (i == 1)
            first = x;
        s = (s + x) % mod;
        t = (t + x * x) % mod;
    }
    long long inv = power(n, mod - 2);
    long long r = (n - 3 + mod) % mod * power(n - 1, mod - 2) % mod;
    long long p = power(r, k);
    s = s * inv % mod;
    t = t * inv % mod;
    long long x = (s + (first - s + mod) * p) % mod;
    long long y = (t + (first * first % mod - t + mod) * p) % mod;
    cout << (y - x * x % mod + mod) % mod;
}
