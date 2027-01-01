#include <bits/stdc++.h>
using namespace std;
const int N = 350 + 10;
const long long inf = 1LL << 60;
long long d[N][N];
int main()
{
    int n, m, q, s, t;
    cin >> n >> m >> q >> s >> t;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            d[i][j] = (i == j ? 0 : inf);
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        long long w;
        scanf("%d%d%lld", &x, &y, &w);
        d[x][y] = min(d[x][y], w);
    }
    for (int k = 1; k <= n; ++k)
    {
        for (int i = 1; i <= n; ++i)
        {
            if (d[i][k] == inf)
                continue;
            for (int j = 1; j <= n; ++j)
            {
                if (d[k][j] != inf)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
            }
        }
    }
    while (q--)
    {
        int x, y;
        long long c;
        scanf("%d%d%lld", &x, &y, &c);
        if (d[y][x] != inf && d[y][x] + c < 0)
        {
            puts("CONFLICT");
            continue;
        }
        long long ans = d[s][t];
        if (d[s][x] != inf && d[y][t] != inf)
            ans = min(ans, d[s][x] + c + d[y][t]);
        if (ans == inf)
            puts("INF");
        else
            printf("%lld\n", ans);
    }
}
