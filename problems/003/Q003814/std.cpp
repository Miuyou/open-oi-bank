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
int a[200005], g[N];
long long f[N];
int main()
{
    int q, n = 1;
    scanf("%d", &q);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d", &a[i]);
        n = max(n, a[i]);
    }
    prepare(n);
    f[1] = g[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        f[i] = f[core[i]] * 6 * e[i];
        g[i] = g[core[i]] * 2;
    }
    for (int i = 1; i <= q; ++i)
    {
        int x = a[i];
        printf("%lld\n", x == 1 ? 0 : (f[x] - 3 * g[x]) / 6);
    }
}
