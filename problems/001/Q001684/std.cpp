#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
int d[N][N], id[N][N];
string a[N];
queue<pair<int, int>> q;
int main()
{
    int n, m, cnt = 0;
    cin >> n >> m;
    memset(d, -1, sizeof(d));
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        for (int j = 0; j < m; ++j)
            if (a[i][j] == 'S')
            {
                d[i][j] = 0;
                id[i][j] = ++cnt;
                q.push({i, j});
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
                id[u][v] = id[x][y];
                q.push({u, v});
            }
            else if (d[u][v] == d[x][y] + 1 && id[u][v] != id[x][y])
                id[u][v] = -1;
        }
    }
    int x = 0, y = 0, z = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
        {
            if (a[i][j] != '.')
                continue;
            if (id[i][j] > 0)
                x++;
            else if (id[i][j] < 0)
                y++;
            else
                z++;
        }
    cout << x << " " << y << " " << z;
}
