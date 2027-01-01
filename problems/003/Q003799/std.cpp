#include <bits/stdc++.h>
using namespace std;
const int N = 1000005;
int p[N], lp[N], tot;
void sieve(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!lp[i])
        {
            lp[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= lp[i] && p[j] <= n / i; ++j)
            lp[i * p[j]] = p[j];
    }
}
int core[N], e[N];
void prepare(int n)
{
    sieve(n);
    for (int i = 2; i <= n; ++i)
    {
        int x = i / lp[i];
        if (lp[x] == lp[i])
        {
            e[i] = e[x] + 1;
            core[i] = core[x];
        }
        else
        {
            e[i] = 1;
            core[i] = x;
        }
    }
}
int a[200005];
long long g[N], f[N];
int main()
{
    int q, k, n = 1;
    scanf("%d%d", &q, &k);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d", &a[i]);
        n = max(n, a[i]);
    }
    prepare(n);
    f[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        g[i] = e[i] == 1 ? 1 : g[i / lp[i]];
        if (e[i] % k == 0)
            g[i] = g[i] * lp[i] + 1;
        f[i] = g[i] * f[core[i]];
    }
    for (int i = 1; i <= q; ++i)
        printf("%lld\n", f[a[i]]);
}
