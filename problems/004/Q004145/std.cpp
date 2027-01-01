#include <bits/stdc++.h>
using namespace std;
const int N = 450 + 10;
const long long INF = 1LL << 60;
long long d[N][N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            d[i][j] = i == j ? 0 : INF;
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y, c, f;
        long long w;
        scanf("%d%d%d%lld%d", &x, &y, &c, &w, &f);
        if (f < c)
            d[x][y] = min(d[x][y], w);
        if (f > 0)
            d[y][x] = min(d[y][x], -w);
    }
    for (int k = 1; k <= n; ++k)
    {
        for (int i = 1; i <= n; ++i)
        {
            if (d[i][k] == INF)
                continue;
            for (int j = 1; j <= n; ++j)
            {
                if (d[k][j] != INF)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
            }
        }
    }
    while (q--)
    {
        int s, t;
        scanf("%d%d", &s, &t);
        if (d[s][t] == INF)
            puts("NO");
        else
            printf("%lld\n", d[s][t]);
    }
}
