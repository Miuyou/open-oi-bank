#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m;
int dx[] = {0, 0, -1, 1}, dy[] = {-1, 1, 0, 0};
int a[N][N], row[N][N], col[N][N], d[N][N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            cin >> a[i][j];
            row[i][j] = row[i][j - 1] + (a[i][j] == 0);
            col[i][j] = col[i - 1][j] + (a[i][j] == 0);
            d[i][j] = -1;
        }
    }
    queue<pair<int, int>> q;
    q.push({1, 1});
    d[1][1] = 0;
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        for (int i = 0; i < 4; ++i)
        {
            int u = x + dx[i] * a[x][y], v = y + dy[i] * a[x][y];
            if (u < 1 || u > n || v < 1 || v > m || d[u][v] != -1)
                continue;
            if (x == u)
            {
                if (row[x][max(y, v)] != row[x][min(y, v) - 1])
                    continue;
            }
            else if (col[max(x, u)][y] != col[min(x, u) - 1][y])
                continue;
            d[u][v] = d[x][y] + 1;
            q.push({u, v});
        }
    }
    cout << d[n][m];
}
