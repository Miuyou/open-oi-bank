#include <bits/stdc++.h>
using namespace std;
const int N = 400 + 10;
int d[N][N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        d[i][i] = INT_MAX;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, c;
        scanf("%d%d%d", &x, &y, &c);
        d[x][y] = max(d[x][y], c);
    }
    for (int k = 1; k <= n; ++k)
    {
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= n; ++j)
            {
                d[i][j] = max(d[i][j], min(d[i][k], d[k][j]));
            }
        }
    }
    while (q--)
    {
        int x, y;
        long long a;
        scanf("%d%d%lld", &x, &y, &a);
        if (x == y)
            puts("0");
        else if (!d[x][y])
            puts("-1");
        else
            printf("%lld\n", (a - 1) / d[x][y] + 1);
    }
}
