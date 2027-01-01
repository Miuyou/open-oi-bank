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
    f[1] = 1 % m;
    for (int i = 2; i <= n; ++i)
    {
        int v = lp[i], x = i / v;
        if (i == v)
            w[v] = power(v, k, m);
        int t = lp[x] == v ? w[v] : (w[v] + m - 1) % m;
        f[i] = 1LL * f[x] * t % m;
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", f[a[i]]);
}
