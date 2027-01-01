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
int q, x[N], y[N];
void read()
{
    scanf("%d", &q);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d", &x[i], &y[i]);
        m = max({m, x[i], y[i]});
    }
    init();
}
long long f[N];
long long s(long long n)
{
    return n * (n + 1) / 2 % mod;
}
int main()
{
    read();
    for (int i = 1; i <= m; ++i)
        f[i] = (f[i - 1] + 1LL * i * i * mu[i]) % mod;
    for (int t = 1; t <= q; ++t)
    {
        int a = x[t], b = y[t];
        long long ans = 0;
        for (int i = 1, j; i <= min(a, b); i = j + 1)
        {
            j = min(a / (a / i), b / (b / i));
            ans = (ans + (f[j] - f[i - 1]) * s(a / i) % mod * s(b / i)) % mod;
        }
        printf("%lld\n", (ans + mod) % mod);
    }
}
