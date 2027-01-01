#include <bits/stdc++.h>
using namespace std;
const int N = 1010, mod = 1000000007;
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
int d[N][N], cnt[N][N], pre[N][N];
string a[N], dir = "DLRU";
queue<pair<int, int>> q;
int main()
{
    int n, m, tx = 0, ty = 0;
    cin >> n >> m;
    memset(d, -1, sizeof(d));
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        for (int j = 0; j < m; ++j)
        {
            if (a[i][j] == 'S')
            {
                d[i][j] = 0;
                cnt[i][j] = 1;
                q.push({i, j});
            }
            if (a[i][j] == 'T')
                tx = i, ty = j;
        }
    }
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        for (int i = 0; i < 4; ++i)
        {
            int u = x + dx[i], v = y + dy[i];
            if (u < 0 || u >= n || v < 0 || v >= m || a[u][v] == '#')
                continue;
            if (d[u][v] == -1)
            {
                d[u][v] = d[x][y] + 1;
                pre[u][v] = i;
                q.push({u, v});
            }
            if (d[u][v] == d[x][y] + 1)
                cnt[u][v] = (cnt[u][v] + cnt[x][y]) % mod;
        }
    }
    if (d[tx][ty] == -1)
    {
        cout << -1;
        return 0;
    }
    cout << d[tx][ty] << " " << cnt[tx][ty] << "\n";
    string ans;
    while (d[tx][ty])
    {
        int k = pre[tx][ty];
        ans += dir[k];
        tx -= dx[k];
        ty -= dy[k];
    }
    reverse(ans.begin(), ans.end());
    cout << ans;
}
