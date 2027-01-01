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
int power(int x, long long k, int m)
{
    int ans = 1 % m;
    x %= m;
    while (k)
    {
        if (k & 1)
            ans = 1LL * ans * x % m;
        x = 1LL * x * x % m;
        k >>= 1;
    }
    return ans;
}
int a[200005], w[N], f[N];
int main()
{
    int q, m, n = 1;
    long long k;
    scanf("%d%lld%d", &q, &k, &m);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d", &a[i]);
        n = max(n, a[i]);
    }
    sieve(n);
    powers(n);
    f[1] = 1 % m;
    for (int i = 2; i <= n; ++i)
    {
        int v = lp[i];
        if (i == v)
            w[i] = power(i, k, m);
        if (i == pw[i])
            f[i] = (i - i / v + 1LL * w[v] * f[i / v]) % m;
        else
            f[i] = 1LL * f[pw[i]] * f[i / pw[i]] % m;
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", f[a[i]]);
}
