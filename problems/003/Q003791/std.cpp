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
int a[N], f[N], sum[N];
int main()
{
    int n, q, m;
    scanf("%d%d%d", &n, &q, &m);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sieve(n);
    powers(n);
    f[1] = 1;
    for (int i = 2; i <= n; ++i)
        f[i] = 1LL * a[pw[i]] * f[i / pw[i]] % m;
    for (int i = 1; i <= n; ++i)
        sum[i] = (sum[i - 1] + f[i]) % m;
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%d\n", (sum[r] - sum[l - 1] + m) % m);
    }
}
