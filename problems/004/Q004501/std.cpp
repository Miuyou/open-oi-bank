#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, a[N], b[N], w[N], start[N];
long long f[450][450], dif[N], ans[N];
void large(int i, int s, int e)
{
    for (int u = s; u < e; u += a[i] + b[i])
    {
        dif[u] += w[i];
        dif[min(u + a[i], e)] -= w[i];
    }
}
int main()
{
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%d%d%d", &a[i], &b[i], &w[i]);
    int d = sqrt(q);
    for (int t = 1; t <= q; ++t)
    {
        int x;
        scanf("%d", &x);
        if (x)
        {
            int p = a[x] + b[x], s = start[x] ? start[x] : t;
            if (p <= d)
            {
                int v = start[x] ? -w[x] : w[x];
                for (int j = 0; j < a[x]; ++j)
                    f[p][(s + j) % p] += v;
            }
            else if (start[x])
                large(x, s, t);
            start[x] = start[x] ? 0 : t;
        }
        for (int j = 1; j <= d; ++j)
            ans[t] += f[j][t % j];
    }
    for (int i = 1; i <= n; ++i)
        if (start[i] && a[i] + b[i] > d)
            large(i, start[i], q + 1);
    for (int t = 1; t <= q; ++t)
    {
        dif[t] += dif[t - 1];
        printf("%lld%c", ans[t] + dif[t], t < q ? ' ' : '\n');
    }
}
