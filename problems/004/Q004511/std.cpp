#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
int mark[N], id[N], meet[230][N];
long long a[N], sum[230], tag[230];
vector<int> g[N];
int main()
{
    int n, m, q, s = 0, h = 0;
    scanf("%d%d%d", &n, &m, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    for (int i = 1; i <= m; ++i)
    {
        int k;
        scanf("%d", &k);
        s += k;
        g[i].resize(k);
        for (int &x : g[i])
            scanf("%d", &x);
    }
    int b = sqrt(s);
    for (int i = 1; i <= m; ++i)
        if ((int)g[i].size() > b)
        {
            id[i] = ++h;
            for (int x : g[i])
            {
                mark[x] = h;
                sum[h] += a[x];
            }
            for (int j = 1; j <= m; ++j)
                for (int x : g[j])
                    if (mark[x] == h)
                        ++meet[h][j];
        }
    while (q--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            long long d;
            scanf("%lld", &d);
            if (id[x])
                tag[id[x]] += d;
            else
            {
                for (int u : g[x])
                    a[u] += d;
                for (int j = 1; j <= h; ++j)
                    sum[j] += d * meet[j][x];
            }
        }
        else
        {
            long long ans = 0;
            if (id[x])
                ans = sum[id[x]];
            else
                for (int u : g[x])
                    ans += a[u];
            for (int j = 1; j <= h; ++j)
                ans += tag[j] * meet[j][x];
            printf("%lld\n", ans);
        }
    }
}
