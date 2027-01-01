#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
char a[N][N];
int id[N][N], seen[N][N], gain[N][N], lib[N * N];
int dx[4] = {-1, 0, 1, 0}, dy[4] = {0, 1, 0, -1};
struct Point
{
    int x, y;
};
Point que[N * N];
void bfs(int x, int y, int k)
{
    int l = 0, r = 1, u = 0, v = 0;
    id[x][y] = k;
    que[0] = {x, y};
    while (l < r)
    {
        Point p = que[l++];
        for (int i = 0; i < 4; ++i)
        {
            int s = p.x + dx[i], t = p.y + dy[i];
            if (a[s][t] == '.' && seen[s][t] != k)
            {
                seen[s][t] = k;
                ++lib[k];
                u = s;
                v = t;
            }
            if (a[s][t] == a[x][y] && !id[s][t])
            {
                id[s][t] = k;
                que[r++] = {s, t};
            }
        }
    }
    if (a[x][y] == 'W' && lib[k] == 1)
        gain[u][v] += r;
}
int main()
{
    int n, m, k = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (a[i][j] != '.' && !id[i][j])
                bfs(i, j, ++k);
        }
    }
    int ans = -1, cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (a[i][j] != '.')
                continue;
            bool ok = gain[i][j] > 0;
            for (int z = 0; z < 4; ++z)
            {
                int x = i + dx[z], y = j + dy[z];
                if (a[x][y] == '.' || (a[x][y] == 'B' && lib[id[x][y]] > 1))
                    ok = true;
            }
            if (!ok)
                continue;
            if (gain[i][j] > ans)
            {
                ans = gain[i][j];
                cnt = 0;
            }
            if (gain[i][j] == ans)
                ++cnt;
        }
    }
    cout << ans << " " << cnt;
}
