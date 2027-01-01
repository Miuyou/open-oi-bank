#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int p[N], cnt, m, mu[N], mn[N];
void init()
{
    mu[1] = 1;
    for (int i = 2; i <= m; ++i)
    {
        if (!mn[i])
        {
            mn[i] = p[++cnt] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= cnt && p[j] <= m / i; ++j)
        {
            int t = p[j] * i;
            mn[t] = p[j];
            if (i % p[j] == 0)
            {
                break;
            }
            mu[t] = -mu[i];
        }
    }
}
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
long long f[N], g[N];
int main()
{
    int n, x, k;
    cin >> n >> x >> k;
    if (n % x || n / x < k)
    {
        cout << 0;
        return 0;
    }
    m = n / x;
    init();
    f[0] = 1;
    for (int i = 1; i <= m; ++i)
        f[i] = f[i - 1] * i % mod;
    g[m] = power(f[m], mod - 2);
    for (int i = m; i; --i)
        g[i - 1] = g[i] * i % mod;
    long long ans = 0;
    for (int i = 1; i <= m / k; ++i)
        if (m % i == 0)
        {
            int t = m / i;
            ans += mu[i] * f[t - 1] % mod * g[k - 1] % mod * g[t - k] % mod;
        }
    cout << (ans % mod + mod) % mod;
}
