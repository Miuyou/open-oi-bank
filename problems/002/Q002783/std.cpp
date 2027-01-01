#include <bits/stdc++.h>
using namespace std;
const int N = 400 + 10;
const long long inf = 1LL << 60;
long long d[N][N];
int a[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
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
        d[x][y] = min(d[x][y], w);
    }
    for (int k = 1; k <= n; ++k)
    {
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= n; ++j)
            {
                d[i][j] = min(d[i][j], d[i][k] + a[k] + d[k][j]);
            }
        }
    }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        printf("%lld\n", d[x][y] == inf ? -1 : d[x][y]);
    }
}
