#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int cnt[1 << 18];
long long power(long long x, long long k)
{
    long long z = 1;
    while (k)
    {
        if (k & 1)
            z = z * x % mod;
        x = x * x % mod;
        k >>= 1;
    }
    return z;
}
int main()
{
    int n, m;
    long long t;
    cin >> n >> m >> t;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++cnt[x];
    }
    int all = (1 << m) - 1;
    for (int j = 0; j < m; ++j)
    {
        for (int s = 0; s <= all; ++s)
            if (s >> j & 1)
                cnt[s] += cnt[s ^ (1 << j)];
    }
    long long z = power(n, t), fail = 0, work = 0;
    for (int s = 1; s <= all; ++s)
    {
        int c = cnt[all ^ s];
        long long v = power(c, t);
        long long w = n * ((z - v + mod) % mod) % mod * power(n - c, mod - 2) % mod;
        if (__builtin_popcount(s) & 1)
        {
            fail = (fail + v) % mod;
            work = (work + w) % mod;
        }
        else
        {
            fail = (fail - v + mod) % mod;
            work = (work - w + mod) % mod;
        }
    }
    cout << fail << " " << work;
}
