#include <bits/stdc++.h>
using namespace std;
const int N = 1000005;
int p[N], phi[N], mu[N], tot, l[200005], r[200005];
long long sum[N];
void sieve(int n)
{
    phi[1] = mu[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        if (!phi[i])
        {
            p[++tot] = i;
            phi[i] = i - 1;
            mu[i] = -1;
        }
        for (int j = 1; j <= tot && p[j] <= n / i; ++j)
        {
            int v = p[j];
            if (i % v == 0)
            {
                phi[i * v] = phi[i] * v;
                mu[i * v] = 0;
                break;
            }
            phi[i * v] = phi[i] * (v - 1);
            mu[i * v] = -mu[i];
        }
        sum[i] = sum[i - 1];
        if (mu[i])
            sum[i] += 1LL * i * phi[i] / 2;
    }
}
int main()
{
    int q, n = 1;
    scanf("%d", &q);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d", &l[i], &r[i]);
        n = max(n, r[i]);
    }
    sieve(n);
    for (int i = 1; i <= q; ++i)
        printf("%lld\n", sum[r[i]] - sum[l[i] - 1]);
}
