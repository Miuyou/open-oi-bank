#include <bits/stdc++.h>
using namespace std;
const int N = 1000005, mod = 998244353;
int p[N], mu[N], tot;
bool bad[N];
void sieve(int n)
{
    mu[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        if (!bad[i])
        {
            p[++tot] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= tot && p[j] <= n / i; ++j)
        {
            int v = p[j];
            bad[i * v] = true;
            if (i % v == 0)
            {
                mu[i * v] = 0;
                break;
            }
            mu[i * v] = -mu[i];
        }
    }
}
int cnt[N], f[N], g[N];
int main()
{
    int n, v = 1;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        v = max(v, x);
        ++cnt[x];
    }
    sieve(v);
    for (int i = 1; i <= v; ++i)
        if (cnt[i])
        {
            f[i] = 1;
            g[i] = cnt[i];
        }
    int best = 0, ways = 0;
    for (int i = 1; i <= v; ++i)
    {
        if (!cnt[i])
            continue;
        if (f[i] > best)
        {
            best = f[i];
            ways = g[i];
        }
        else if (f[i] == best)
            ways = (ways + g[i]) % mod;
        for (int d = 2; d <= v / i; ++d)
        {
            int x = i * d;
            if (!mu[d] || !cnt[x])
                continue;
            int cur = 1LL * g[i] * cnt[x] % mod;
            if (f[i] + 1 > f[x])
            {
                f[x] = f[i] + 1;
                g[x] = cur;
            }
            else if (f[i] + 1 == f[x])
                g[x] = (g[x] + cur) % mod;
        }
    }
    printf("%d %d\n", best, ways);
}
