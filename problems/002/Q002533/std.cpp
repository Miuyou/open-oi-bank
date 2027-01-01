#include <bits/stdc++.h>
using namespace std;
int n, m, k, tx, ty, ans;
string a[20];
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
bool vis[20][20];
void dfs(int x, int y, int left)
{
    int d = abs(x - tx) + abs(y - ty);
    if (d > left || (left - d) % 2)
        return;
    if (!d)
    {
        if (!left)
            ans++;
        return;
    }
    vis[x][y] = true;
    for (int i = 0; i < 4; ++i)
    {
        int u = x + dx[i], v = y + dy[i];
        if (u < 0 || u >= n || v < 0 || v >= m || vis[u][v] || a[u][v] == '#')
            continue;
        dfs(u, v, left - 1);
    }
    vis[x][y] = false;
}
int main()
{
    int sx = 0, sy = 0, cnt = 0;
    cin >> n >> m >> k;
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        for (int j = 0; j < m; ++j)
        {
            if (a[i][j] == 'S')
                sx = i, sy = j;
            if (a[i][j] == 'T')
                tx = i, ty = j;
            cnt += a[i][j] != '#';
        }
    }
    if (cnt > k)
        dfs(sx, sy, k);
    cout << ans;
}
