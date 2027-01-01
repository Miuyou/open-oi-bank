#include <bits/stdc++.h>
using namespace std;

const int mod = 998244353;

long long inv(long long x)
{
    long long r = 1;
    for (int i = mod - 2; i; i >>= 1)
    {
        if (i & 1)
            r = r * x % mod;
        x = x * x % mod;
    }
    return r;
}

const int N = 2005;
long long fac[N], ifac[N];
int main()
{
    int m;
    cin >> m;
    fac[0] = 1;
    for (int i = 1; i <= 2001; ++i)
        fac[i] = fac[i - 1] * i % mod;
    ifac[2001] = inv(fac[2001]);
    for (int i = 2001; i >= 1; --i)
        ifac[i - 1] = ifac[i] * i % mod;
    vector<long long> f(1, 1);
    long long all = 1;
    while (m--)
    {
        int n, w;
        cin >> n >> w;
        for (int i = 1; i <= n; ++i)
            all = all * 2 % mod;
        vector<long long> g(f.size() + (n + 1) / 2 * w);
        for (int k = 0; 2 * k <= n + 1; ++k)
        {
            long long c = fac[n + 1] * ifac[2 * k] % mod * ifac[n + 1 - 2 * k] % mod;
            for (int j = 0; j < (int)f.size(); ++j)
                g[j + k * w] = (g[j + k * w] + f[j] * c) % mod;
        }
        f.swap(g);
    }
    long long z = inv(all);
    for (int i = 0; i < (int)f.size(); ++i)
    {
        if (i)
            cout << ' ';
        cout << f[i] * z % mod;
    }
}
