#include <bits/stdc++.h>
using namespace std;
long long mod;
long long power(long long x, long long y)
{
    long long t = 1;
    x = (x % mod + mod) % mod;
    for (; y; y >>= 1)
    {
        if (y & 1)
            t = t * x % mod;
        x = x * x % mod;
    }
    return t;
}
int main()
{
    long long n, a, b, m;
    cin >> n >> a >> b >> m;
    mod = m * 2;
    long long s = power(a + b, n), d = power(a - b, n);
    cout << (s + d) % mod / 2 << " " << (s - d + mod) % mod / 2 << "\n";
}
