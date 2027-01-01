#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m, k, d[N][N];
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
int sx, sy, tx, ty;
string a[N];
void read()
{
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
        }
    }
}
bool valid(int x, int y)
{
    return x >= 0 && x < n && y >= 0 && y < m && a[x][y] != '#';
}
queue<pair<int, int>> q;
int main()
{
    read();
    memset(d, -1, sizeof(d));
    d[sx][sy] = 0;
    q.push({sx, sy});
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        for (int i = 0; i < 4; ++i)
            for (int j = 1; j <= k; ++j)
            {
                int u = x + j * dx[i], v = y + j * dy[i];
                if (!valid(u, v))
                    break;
                if (d[u][v] != -1)
                {
                    if (d[u][v] <= d[x][y])
                        break;
                    continue;
                }
                d[u][v] = d[x][y] + 1;
                q.push({u, v});
            }
    }
    cout << d[tx][ty];
}
