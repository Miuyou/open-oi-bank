#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m, id[N][N], cnt, area;
char a[N][N];
int dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0};
void bfs(int x, int y, int color)
{
    queue<pair<int, int>> q;
    q.push({x, y});
    id[x][y] = color;
    int wall = 0, sum = 0;
    bool ok = true;
    while (!q.empty())
    {
        auto [i, j] = q.front();
        q.pop();
        ++sum;
        if (i == 1 || i == n || j == 1 || j == m)
            ok = false;
        for (int t = 0; t < 4; ++t)
        {
            int u = i + dx[t], v = j + dy[t];
            if (u < 1 || u > n || v < 1 || v > m)
                continue;
            if (a[u][v] == a[i][j])
            {
                if (!id[u][v])
                {
                    id[u][v] = color;
                    q.push({u, v});
                }
            }
            else if (a[u][v] == '#')
            {
                if (wall && wall != id[u][v])
                    ok = false;
                if (!wall)
                    wall = id[u][v];
            }
        }
    }
    if (a[x][y] == '.' && wall && ok)
    {
        ++cnt;
        area += sum;
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    int color = 0;
    for (char c : {'#', '.'})
    {
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= m; ++j)
            {
                if (a[i][j] == c && !id[i][j])
                    bfs(i, j, ++color);
            }
        }
    }
    cout << cnt << " " << area;
}
