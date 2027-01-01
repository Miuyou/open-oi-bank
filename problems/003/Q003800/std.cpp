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
int tau[N];
void divisors(int n)
{
    prepare(n);
    tau[1] = 1;
    for (int i = 2; i <= n; ++i)
        tau[i] = tau[core[i]] * (e[i] + 1);
}
int a[200005], best[N], cnt[N];
int main()
{
    int q, v = 1;
    scanf("%d", &q);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    divisors(v);
    for (int i = 1; i <= v; ++i)
    {
        if (tau[i] > tau[best[i - 1]])
        {
            best[i] = i;
            cnt[i] = 1;
        }
        else
        {
            best[i] = best[i - 1];
            cnt[i] = cnt[i - 1] + (tau[i] == tau[best[i]]);
        }
    }
    for (int i = 1; i <= q; ++i)
    {
        int x = a[i];
        printf("%d %d %d\n", tau[best[x]], best[x], cnt[x]);
    }
}
