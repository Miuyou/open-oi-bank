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
int l[200005], r[200005];
long long f[N], sum[N];
int main()
{
    int q, n = 1;
    scanf("%d", &q);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d", &l[i], &r[i]);
        n = max(n, r[i]);
    }
    prepare(n);
    f[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        f[i] = f[core[i]] * (2 * e[i] + 1);
        sum[i] = sum[i - 1] + (f[i] - 1) / 2;
    }
    for (int i = 1; i <= q; ++i)
        printf("%lld\n", sum[r[i]] - sum[l[i] - 1]);
}
