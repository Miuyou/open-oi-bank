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

long long w[3005];
long long calc(int l, int r, int k)
{
    if (k < 0)
        return 0;
    vector<long long> f(k + 1), g(k + 1);
    f[0] = g[0] = 1;
    for (int i = l; i <= r; ++i)
    {
        for (int j = k; j >= 1; --j)
            f[j] = (g[j] + w[i] * f[j - 1]) % mod;
        f.swap(g);
    }
    return g[k];
}
int main()
{
    int n, k;
    cin >> n >> k;
    long long c = 1;
    for (int i = 1, a, b; i <= n; ++i)
    {
        cin >> a >> b;
        w[i] = a * inv(b) % mod;
        c = c * b % mod * inv(a + b) % mod;
    }
    long long ans = calc(2, n, k) + w[1] * calc(3, n - 1, k - 1);
    cout << ans % mod * c % mod;
}
