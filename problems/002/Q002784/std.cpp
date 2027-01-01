#include <bits/stdc++.h>
using namespace std;
const int N = 350 + 10;
const long long inf = 1LL << 60;
long long d[N][N];
int a[N], f[N][N];
int main()
{
    int n, m, q;
    long long l;
    cin >> n >> m >> q >> l;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        for (int j = 1; j <= n; ++j)
            d[i][j] = (i == j ? 0 : inf);
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        long long w;
        scanf("%d%d%lld", &x, &y, &w);
        d[x][y] = d[y][x] = min(d[x][y], w);
    }
    for (int k = 1; k <= n; ++k)
    {
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= n; ++j)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            f[i][j] = (d[i][j] <= l ? 1 : n + 1);
        f[i][i] = 0;
    }
    for (int k = 1; k <= n; ++k)
    {
        if (!a[k])
            continue;
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= n; ++j)
                f[i][j] = min(f[i][j], f[i][k] + f[k][j]);
        }
    }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (x == y)
            puts("0");
        else
            printf("%d\n", f[x][y] > n ? -1 : f[x][y] - 1);
    }
}
