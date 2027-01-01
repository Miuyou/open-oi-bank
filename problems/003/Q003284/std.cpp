#include <bits/stdc++.h>
using namespace std;
const int N = 505;
int f[N][N][16], g[N][N][16];
char a[N], b[N];
int main()
{
    int n, m, t;
    cin >> n >> m >> t >> (a + 1) >> (b + 1);
    memset(f, -1, sizeof f);
    memset(g, -1, sizeof g);
    for (int i = 0; i <= n; ++i)
    {
        for (int j = 0; j <= m; ++j)
        {
            f[i][j][0] = 0;
            if (!i || !j)
                continue;
            for (int k = 1; k <= t; ++k)
            {
                if (a[i] == b[j])
                {
                    int x = max(g[i - 1][j - 1][k], f[max(0, i - 2)][max(0, j - 2)][k - 1]);
                    if (x >= 0)
                        g[i][j][k] = x + 1;
                }
                f[i][j][k] = max({f[i - 1][j][k], f[i][j - 1][k], g[i][j][k]});
            }
        }
    }
    cout << f[n][m][t];
}
