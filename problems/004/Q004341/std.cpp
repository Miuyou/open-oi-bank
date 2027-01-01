#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
char a[N][N];
int g[N][N], dx[] = {-2, -2, -1, 1}, dy[] = {-1, 1, -2, -2}, n, m;
bool ok(int x, int y)
{
    return x >= 1 && x <= n && y >= 1 && y <= m && a[x][y] == '.';
}
int ways(int x, int y, int t)
{
    int ans = 0;
    for (int k = 0; k < 4; ++k)
    {
        int u = x + dx[k], v = y + dy[k];
        if (ok(u, v) && g[u][v] == t)
            ++ans;
    }
    return ans;
}
int main()
{
    int q;
    scanf("%d%d%d", &n, &m, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%s", a[i] + 1);
    for (int s = 2; s <= n + m; ++s)
        for (int i = max(1, s - m); i <= min(n, s - 1); ++i)
        {
            int j = s - i;
            if (!ok(i, j))
                continue;
            bool vis[5] = {};
            for (int k = 0; k < 4; ++k)
            {
                int x = i + dx[k], y = j + dy[k];
                if (ok(x, y))
                    vis[g[x][y]] = 1;
            }
            while (vis[g[i][j]])
                ++g[i][j];
        }
    while (q--)
    {
        int x, y, u, v;
        scanf("%d%d%d%d", &x, &y, &u, &v);
        printf("%d\n", ways(x, y, g[u][v]) + ways(u, v, g[x][y]));
    }
}
