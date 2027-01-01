#include <bits/stdc++.h>
using namespace std;
const int N = 410;
const int mod = 1000000007;
const int dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0};
int n, m, h[N][N], f[N][N], g[N][N];
void dfs(int x, int y)
{
    if (f[x][y])
        return;
    f[x][y] = g[x][y] = 1;
    for (int i = 0; i < 4; ++i)
    {
        int a = x + dx[i], b = y + dy[i];
        if (a < 1 || a > n || b < 1 || b > m || h[a][b] >= h[x][y])
            continue;
        dfs(a, b);
        int z = f[a][b] + 1;
        if (z > f[x][y])
        {
            f[x][y] = z;
            g[x][y] = g[a][b];
        }
        else if (z == f[x][y])
            g[x][y] = (g[x][y] + g[a][b]) % mod;
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            scanf("%d", &h[i][j]);
    int ans = 0, cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            dfs(i, j);
            if (f[i][j] > ans)
            {
                ans = f[i][j];
                cnt = g[i][j];
            }
            else if (f[i][j] == ans)
                cnt = (cnt + g[i][j]) % mod;
        }
    }
    cout << ans << " " << cnt;
}
