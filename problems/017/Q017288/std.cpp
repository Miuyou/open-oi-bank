#include <bits/stdc++.h>
using namespace std;
const int N = 610;
int h[N][N], w[N][N], dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0};
long long f[N][N];
struct cell
{
    int x, y;
    bool operator<(const cell &u) const
    {
        return h[x][y] < h[u.x][u.y];
    }
} a[N * N];
int main()
{
    int n, m, s, t, k = 0;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            cin >> h[i][j];
            a[++k] = {i, j};
            f[i][j] = -1;
        }
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> w[i][j];
    sort(a + 1, a + k + 1);
    f[s][t] = w[s][t];
    long long ans = 0;
    for (int i = 1; i <= k; ++i)
    {
        int x = a[i].x, y = a[i].y;
        if (f[x][y] < 0)
            continue;
        ans = max(ans, f[x][y]);
        for (int j = 0; j < 4; ++j)
        {
            int u = x + dx[j], v = y + dy[j];
            if (u < 1 || u > n || v < 1 || v > m || h[u][v] <= h[x][y])
                continue;
            f[u][v] = max(f[u][v], f[x][y] + w[u][v]);
        }
    }
    cout << ans;
}
