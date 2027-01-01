#include <bits/stdc++.h>
using namespace std;
long long countp(long long n, long long p)
{
    long long t = 0;
    while (n)
    {
        n /= p;
        t += n;
    }
    return t;
}
const int mod = 998244353;
long long n, x, f[45];
int k;
void work(long long p)
{
    long long t = countp(n, p), v = p % mod, s = v, a = 1, b = 0;
    while (t)
    {
        if (t & 1)
        {
            b = (b + a * s) % mod;
            a = a * v % mod;
        }
        s = s * (1 + v) % mod;
        v = v * v % mod;
        t >>= 1;
    }
    for (int j = k; j; --j)
        f[j] = (f[j] + f[j - 1] * b) % mod;
}
int main()
{
    cin >> n >> x >> k;
    f[0] = 1;
    for (long long i = 2; i * i <= x; ++i)
        if (x % i == 0)
        {
            work(i);
            while (x % i == 0)
                x /= i;
        }
    if (x > 1)
        work(x);
    cout << f[k];
}
