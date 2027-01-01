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
int pw[N];
void powers(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        int x = i / lp[i];
        pw[i] = lp[i];
        if (lp[x] == lp[i])
            pw[i] *= pw[x];
    }
}
int sig[N];
void prepare(int n)
{
    sieve(n);
    powers(n);
    sig[1] = 1;
    for (int i = 2; i <= n; ++i)
        sig[i] = sig[i / lp[i]] + pw[i] * sig[i / pw[i]];
}
int l[200005], r[200005];
long long a[N], b[N];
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
    for (int i = 1; i <= n; ++i)
    {
        int d = sig[i] - 2 * i;
        a[i] = a[i - 1] + max(0, -d);
        b[i] = b[i - 1] + max(0, d);
    }
    for (int i = 1; i <= q; ++i)
        printf("%lld %lld\n", a[r[i]] - a[l[i] - 1], b[r[i]] - b[l[i] - 1]);
}
