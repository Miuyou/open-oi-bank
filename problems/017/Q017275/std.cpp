#include <bits/stdc++.h>
using namespace std;
const int N = 1010, inf = 1000000000;
int a[N][N], f[N][N], g[N][N], l[2 * N], r[2 * N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    for (int i = 2; i <= n + m; ++i)
        cin >> l[i] >> r[i];
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            f[i][j] = inf;
            g[i][j] = -inf;
            if (i < l[i + j] || i > r[i + j])
                continue;
            if (i == 1 && j == 1)
                f[i][j] = g[i][j] = a[i][j];
            if (i > 1 && f[i - 1][j] != inf)
            {
                f[i][j] = min(f[i][j], f[i - 1][j] + a[i][j]);
                g[i][j] = max(g[i][j], g[i - 1][j] + a[i][j]);
            }
            if (j > 1 && f[i][j - 1] != inf)
            {
                f[i][j] = min(f[i][j], f[i][j - 1] + a[i][j]);
                g[i][j] = max(g[i][j], g[i][j - 1] + a[i][j]);
            }
        }
    }
    if (f[n][m] == inf)
        cout << 0;
    else
        cout << (g[n][m] - f[n][m]) / 2 + 1;
}
