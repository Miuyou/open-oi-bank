#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long f[64], g[64];
long long power(long long a, long long b)
{
    long long ans = 1;
    for (; b; b >>= 1)
    {
        if (b & 1)
            ans = ans * a % mod;
        a = a * a % mod;
    }
    return ans;
}
int main()
{
    long long n;
    int q;
    cin >> n >> q;
    vector<long long> p;
    for (long long i = 2; i * i <= n; ++i)
        if (n % i == 0)
        {
            p.push_back(i);
            while (n % i == 0)
                n /= i;
        }
    if (n > 1)
        p.push_back(n);
    f[0] = 1;
    for (int i = 1; i <= 60; ++i)
        f[i] = f[i - 1] * i % mod;
    g[60] = power(f[60], mod - 2);
    for (int i = 60; i; --i)
        g[i - 1] = g[i] * i % mod;
    while (q--)
    {
        long long x, y;
        cin >> x >> y;
        int len = 0;
        long long ans = 1;
        for (long long t : p)
        {
            int d = 0;
            while (x % t == 0)
            {
                x /= t;
                ++d;
            }
            while (y % t == 0)
            {
                y /= t;
                --d;
            }
            len += abs(d);
            ans = ans * g[abs(d)] % mod;
        }
        cout << len << " " << ans * f[len] % mod << "\n";
    }
}
