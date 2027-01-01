#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
int c[N], w[N], f[N][N], g[N][N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        cin >> c[i] >> w[i];
    for (int i = 1; i <= n; ++i)
        for (int j = 0; j <= m; ++j)
        {
            f[i][j] = f[i - 1][j];
            if (j >= c[i])
                f[i][j] = max(f[i][j], f[i - 1][j - c[i]] + w[i]);
        }
    for (int i = n; i >= 1; --i)
        for (int j = 0; j <= m; ++j)
        {
            g[i][j] = g[i + 1][j];
            if (j >= c[i])
                g[i][j] = max(g[i][j], g[i + 1][j - c[i]] + w[i]);
        }
    while (q--)
    {
        int i, p, ans = -1;
        cin >> i >> p;
        for (int x = 0; x <= m - p; ++x)
            ans = max(ans, w[i] + f[max(0, i - 2)][x] + g[i + 2][m - p - x]);
        cout << ans << '\n';
    }
}
