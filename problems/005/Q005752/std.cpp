#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long power(long long a, int b)
{
    long long t = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            t = t * a % mod;
    return t;
}

const int N = 500010;
long long f[N], g[N];
void init(int n)
{
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
        f[i] = f[i - 1] * i % mod;
    g[n] = power(f[n], mod - 2);
    for (int i = n; i; --i)
        g[i - 1] = g[i] * i % mod;
}
long long C(int n, int m)
{
    if (m < 0 || m > n)
        return 0;
    return f[n] * g[m] % mod * g[n - m] % mod;
}

int main()
{
    int n, k;
    cin >> n >> k;
    init(n);
    int m = n - k;
    long long ans = 0;
    for (int i = 0; i <= m; ++i)
    {
        long long x = C(m, i) * power(m - i, n - 2) % mod;
        if (i % 2)
            ans -= x;
        else
            ans += x;
    }
    cout << (ans % mod + mod) % mod * C(n, k) % mod;
}
