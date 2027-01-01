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
int m[200005], a[200005], best[N], val[N];
int main()
{
    int n, w, v = 1;
    scanf("%d%d", &n, &w);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &m[i], &a[i]);
        v = max(v, m[i]);
    }
    sieve(v);
    long long ans = 1 % w;
    for (int i = 1; i <= n; ++i)
    {
        int x = m[i];
        while (x > 1)
        {
            int d = lp[x], h = 1;
            do
            {
                x /= d;
                h *= d;
            } while (lp[x] == d);
            if (best[d])
            {
                int k = min(h, best[d]);
                if (a[i] % k != val[d] % k)
                {
                    puts("-1");
                    return 0;
                }
                ans = ans * k % w;
            }
            if (h > best[d])
                best[d] = h, val[d] = a[i] % h;
        }
    }
    printf("%lld\n", ans);
}
