#include <bits/stdc++.h>
using namespace std;
const int N = 350 + 10;
const int M = 200000 + 10;
const long long inf = 1LL << 60;
int a[M], b[M], w[M], mn[N][N], cnt[N][N];
long long d[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            mn[i][j] = INT_MAX;
    }
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &a[i], &b[i], &w[i]);
        int x = a[i], y = b[i];
        if (w[i] < mn[x][y])
        {
            mn[x][y] = w[i];
            cnt[x][y] = 1;
        }
        else if (w[i] == mn[x][y])
            cnt[x][y]++;
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            d[i][j] = mn[i][j] == INT_MAX ? inf : mn[i][j];
        d[i][i] = 0;
    }
    for (int k = 1; k <= n; ++k)
    {
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= n; ++j)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        }
    }
    for (int i = 1; i <= m; ++i)
    {
        int x = a[i], y = b[i];
        bool ok = w[i] > mn[x][y] || cnt[x][y] > 1;
        if (!ok)
        {
            for (int j = 1; j <= n; ++j)
            {
                if (j == x || j == y)
                    continue;
                if (d[x][j] + d[j][y] <= w[i])
                {
                    ok = true;
                    break;
                }
            }
        }
        putchar(ok ? '1' : '0');
    }
    puts("");
}
