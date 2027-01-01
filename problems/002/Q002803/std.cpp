#include <bits/stdc++.h>
using namespace std;
const int N = 300 + 10;
const long long inf = 1LL << 60;
long long d[N][N];
bool bad[N][N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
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
                if (d[k][j] == inf)
                    continue;
                d[i][j] = max(-inf, min(d[i][j], d[i][k] + d[k][j]));
            }
        }
    }
    for (int k = 1; k <= n; ++k)
    {
        if (d[k][k] >= 0)
            continue;
        for (int i = 1; i <= n; ++i)
        {
            if (d[i][k] == inf)
                continue;
            for (int j = 1; j <= n; ++j)
            {
                if (d[k][j] != inf)
                    bad[i][j] = true;
            }
        }
    }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (d[x][y] == inf)
            puts("NA");
        else if (bad[x][y])
            puts("LOW");
        else
            printf("%lld\n", d[x][y]);
    }
}
