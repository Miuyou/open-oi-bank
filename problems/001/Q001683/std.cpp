#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
int d[N][N][2];
string a[N];
struct node
{
    int x, y, c;
};
queue<node> q;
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
                d[i][j][0] = 0;
                q.push({i, j, 0});
            }
            if (a[i][j] == 'T')
                tx = i, ty = j;
        }
    }
    while (!q.empty())
    {
        auto [x, y, c] = q.front();
        q.pop();
        for (int i = 0; i < 4; ++i)
        {
            int u = x + dx[i], v = y + dy[i];
            if (u < 0 || u >= n || v < 0 || v >= m)
                continue;
            int k = c + (a[u][v] == '#');
            if (k > 1 || d[u][v][k] != -1)
                continue;
            d[u][v][k] = d[x][y][c] + 1;
            q.push({u, v, k});
        }
    }
    int x = d[tx][ty][0], y = d[tx][ty][1];
    if (x >= 0 && (y == -1 || x <= y))
        cout << x << " 0";
    else if (y >= 0)
        cout << y << " 1";
    else
        cout << -1;
}
