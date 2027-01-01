#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[510], g[510];
int power(long long a, long long b)
{
    long long x = 1;
    while (b)
    {
        if (b & 1)
            x = x * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return x;
}
int main()
{
    long long n, pre = 0;
    int m, q;
    cin >> n >> m >> q;
    f[0] = 1;
    while (q--)
    {
        long long t;
        int l, r;
        cin >> t >> l >> r;
        int sum = f[0], last = 0;
        for (int v = 1; v <= m; ++v)
        {
            int x = power(v, t - pre);
            g[v] = (1LL * f[v] * x + 1LL * sum * ((x - last + mod) % mod)) % mod;
            if (v < l || v > r)
                g[v] = 0;
            last = x;
            sum = (sum + f[v]) % mod;
        }
        copy(g, g + m + 1, f);
        pre = t;
    }
    int ans = 0;
    for (int i = 1; i <= m; ++i)
        ans = (ans + f[i]) % mod;
    cout << 1LL * ans * power(m, n - pre) % mod;
}
