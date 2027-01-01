#include <bits/stdc++.h>
using namespace std;
const int N = 75;
char a[N][N][N];
bool vis[N][N][N];
int dx[] = {1, -1, 0, 0, 0, 0}, dy[] = {0, 0, 1, -1, 0, 0}, dz[] = {0, 0, 0, 0, 1, -1};
struct node
{
    int x, y, z;
};
queue<node> q;
int main()
{
    int h, n, m;
    cin >> h >> n >> m;
    for (int i = 1; i <= h; ++i)
        for (int j = 1; j <= n; ++j)
            scanf("%s", a[i][j] + 1);
    int ans = 0, cnt = 0;
    q.push({0, 0, 0});
    vis[0][0][0] = true;
    while (!q.empty())
    {
        auto [x, y, z] = q.front();
        q.pop();
        for (int i = 0; i < 6; ++i)
        {
            int u = x + dx[i], v = y + dy[i], w = z + dz[i];
            if (u < 0 || u > h + 1 || v < 0 || v > n + 1 || w < 0 || w > m + 1)
                continue;
            if (a[u][v][w] == '#')
                ans++;
            else if (!vis[u][v][w])
            {
                vis[u][v][w] = true;
                q.push({u, v, w});
            }
        }
    }
    for (int i = 1; i <= h; ++i)
        for (int j = 1; j <= n; ++j)
            for (int k = 1; k <= m; ++k)
                if (a[i][j][k] == '.' && !vis[i][j][k])
                    cnt++;
    cout << ans << " " << cnt;
}
