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
int a[200005], w[200005], other[N], best[N];
long long sum[N];
int main()
{
    int n, k, v = 1;
    scanf("%d%d", &n, &k);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &a[i], &w[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i], u = 1, y = 1;
        while (x > 1)
        {
            int d = lp[x], e = 0;
            while (x % d == 0)
            {
                x /= d;
                ++e;
            }
            e %= k;
            if (!e)
                continue;
            for (int j = 0; j < e; ++j)
                u *= d;
            for (int j = e; j < k && y <= v; ++j)
            {
                if (y > v / d)
                    y = v + 1;
                else
                    y *= d;
            }
        }
        other[u] = y;
        sum[u] += w[i];
        best[u] = max(best[u], w[i]);
    }
    long long ans = 0;
    for (int i = 1; i <= v; ++i)
    {
        int j = other[i];
        if (!j)
            continue;
        if (i == j)
            ans += best[i];
        else if (j > v || !other[j])
            ans += sum[i];
        else if (i < j)
            ans += max(sum[i], sum[j]);
    }
    printf("%lld\n", ans);
}
