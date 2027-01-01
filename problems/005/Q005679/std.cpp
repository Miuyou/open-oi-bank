#include <bits/stdc++.h>
using namespace std;
const int N = 510;
int n, m, dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, 1, -1};
char a[N][N];
int dfn[N][N], low[N][N], tot, cnt, ans = -1, ways;
void dfs(int x, int y, int fa)
{
    dfn[x][y] = low[x][y] = ++tot;
    int k = fa != 0;
    for (int i = 0; i < 4; ++i)
    {
        int u = x + dx[i], v = y + dy[i];
        if (a[u][v] != '#' || (fa && dfn[u][v] == fa))
            continue;
        if (!dfn[u][v])
        {
            dfs(u, v, dfn[x][y]);
            low[x][y] = min(low[x][y], low[u][v]);
            if (low[u][v] >= dfn[x][y])
                ++k;
        }
        else
            low[x][y] = min(low[x][y], dfn[u][v]);
    }
    if (k > ans)
    {
        ans = k;
        ways = 0;
    }
    if (k == ans)
        ++ways;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == '#' && !dfn[i][j])
            {
                ++cnt;
                dfs(i, j, 0);
            }
    cout << cnt - 1 + ans << " " << ways;
}
