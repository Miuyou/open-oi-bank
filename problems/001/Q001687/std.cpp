#include <bits/stdc++.h>
using namespace std;
const int N = 910;
int n, m, d[N][N], go[N][4];
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
int sx, sy, tx, ty;
string a[N];
void read()
{
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        for (int j = 0; j < m; ++j)
        {
            if (a[i][j] == 'A')
                sx = i, sy = j;
            if (a[i][j] == 'B')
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
    for (int i = 0; i < n * m; ++i)
        for (int j = 0; j < 4; ++j)
        {
            int x = i / m + dx[j], y = i % m + dy[j];
            go[i][j] = valid(x, y) ? x * m + y : i;
        }
    memset(d, -1, sizeof(d));
    int s = sx * m + sy, t = tx * m + ty;
    q.push({s, t});
    d[s][t] = 0;
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        if (x == y)
        {
            cout << d[x][y];
            return 0;
        }
        for (int i = 0; i < 4; ++i)
        {
            int u = go[x][i], v = go[y][i];
            if (d[u][v] != -1)
                continue;
            d[u][v] = d[x][y] + 1;
            q.push({u, v});
        }
    }
    cout << -1;
}
