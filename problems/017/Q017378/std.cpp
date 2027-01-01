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
int d[100010], l[100010], r[100010];
long long f[100010], pre[100010];
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    for (int i = 1; i <= n; ++i)
        cin >> d[i] >> l[i] >> r[i];
    long long inv = power(n, mod - 2);
    f[0] = 1;
    for (int t = 0; t <= a; ++t)
    {
        pre[t] = (f[t] + (t ? pre[t - 1] : 0)) % mod;
        long long p = f[t] * inv % mod;
        for (int i = 1; i <= n; ++i)
        {
            int x = t + d[i];
            if (x <= a)
                f[x] = (f[x] + p) % mod;
        }
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = max(0, b - r[i]), y = a - l[i];
        if (x > y)
            continue;
        long long v = pre[y] - (x ? pre[x - 1] : 0);
        ans = (ans + v + mod) % mod;
    }
    cout << ans * inv % mod;
}
