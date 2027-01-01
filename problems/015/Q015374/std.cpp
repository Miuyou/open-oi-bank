#include <bits/stdc++.h>
using namespace std;
const int N = 410, mod = 1000000007;
string a[25];
int g[N][4], d[N][N], f[N][N];
int dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0};
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            int u = i * m + j;
            for (int k = 0; k < 4; ++k)
            {
                int x = i + dx[k], y = j + dy[k];
                g[u][k] = u;
                if (x >= 0 && x < n && y >= 0 && y < m && a[x][y] == '.')
                    g[u][k] = x * m + y;
            }
        }
    }
    memset(d, -1, sizeof(d));
    queue<pair<int, int>> q;
    q.push({0, n * m - 1});
    d[0][n * m - 1] = 0;
    f[0][n * m - 1] = 1;
    while (!q.empty())
    {
        auto [u, v] = q.front();
        q.pop();
        for (int k = 0; k < 4; ++k)
        {
            int x = g[u][k], y = g[v][k];
            if (d[x][y] == -1)
            {
                d[x][y] = d[u][v] + 1;
                q.push({x, y});
            }
            if (d[x][y] == d[u][v] + 1)
                f[x][y] = (f[x][y] + f[u][v]) % mod;
        }
    }
    int ans = -1, cnt = 0;
    for (int i = 0; i < n * m; ++i)
        if (d[i][i] >= 0)
        {
            if (ans == -1 || d[i][i] < ans)
            {
                ans = d[i][i];
                cnt = f[i][i];
            }
            else if (d[i][i] == ans)
                cnt = (cnt + f[i][i]) % mod;
        }
    cout << ans << " " << cnt;
}
