#include <bits/stdc++.h>
using namespace std;
const int N = 510, inf = 2000000000;
int n, m, b, h[N][N], d[N][N];
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
int sx, sy, tx, ty;
string a[N];
void read()
{
    cin >> n >> m >> b;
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
void flood()
{
    queue<pair<int, int>> q;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
        {
            h[i][j] = inf;
            if (a[i][j] == 'W')
                q.push({i, j}), h[i][j] = 0;
        }
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        for (int i = 0; i < 4; ++i)
        {
            int u = x + dx[i], v = y + dy[i];
            if (!valid(u, v) || h[u][v] != inf)
                continue;
            h[u][v] = h[x][y] + 2;
            q.push({u, v});
        }
    }
}
bool check(int t)
{
    if (t >= h[sx][sy])
        return false;
    for (int i = 0; i < n; ++i)
        fill(d[i], d[i] + m, -1);
    queue<pair<int, int>> q;
    d[sx][sy] = t;
    q.push({sx, sy});
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        if (x == tx && y == ty)
            return true;
        for (int i = 0; i < 4; ++i)
        {
            int u = x + dx[i], v = y + dy[i];
            if (!valid(u, v) || d[u][v] >= 0 || d[x][y] + 1 >= h[u][v])
                continue;
            d[u][v] = d[x][y] + 1;
            q.push({u, v});
        }
    }
    return false;
}
int main()
{
    read();
    flood();
    int l = -1, r = b + 1;
    while (l + 1 < r)
    {
        int mid = l + (r - l) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid;
    }
    cout << l;
}
