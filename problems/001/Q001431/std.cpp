#include <bits/stdc++.h>
using namespace std;
const int N = 1205;
char a[N][N];
int f[4][N][N], g[4][N][N];
int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    for (int k = 0; k < 4; ++k)
    {
        for (int x = 1; x <= n; ++x)
            for (int y = 1; y <= m; ++y)
            {
                int i = dx[k] > 0 ? n + 1 - x : x;
                int j = dy[k] > 0 ? m + 1 - y : y;
                int u = i + dx[k], v = j + dy[k];
                if (a[i][j] == '*')
                {
                    f[k][i][j] = f[k][u][v] + 1;
                    g[k][i][j] = g[k][u][v] + 1;
                }
                else
                    g[k][i][j] = f[k][u][v] + 1;
            }
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            if (a[i][j] != '*')
                continue;
            for (int k = 0; k < 4; ++k)
            {
                int h = g[k][i][j];
                for (int t = 0; t < 4; ++t)
                    if (t != k)
                        h = min(h, f[t][i][j]);
                ans += max(0, h - f[k][i][j]);
            }
        }
    cout << ans;
}
