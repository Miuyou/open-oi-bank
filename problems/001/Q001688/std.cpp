#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m, d[N][N][2];
bool vis[N][N][2];
int dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0};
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
struct node
{
    int x, y, k;
};
deque<node> q;
int main()
{
    read();
    memset(d, 0x3f, sizeof(d));
    for (int k = 0; k < 2; ++k)
    {
        q.push_back({sx, sy, k});
        d[sx][sy][k] = 0;
    }
    while (!q.empty())
    {
        auto [x, y, k] = q.front();
        q.pop_front();
        if (vis[x][y][k])
            continue;
        vis[x][y][k] = true;
        if (x == tx && y == ty)
        {
            cout << d[x][y][k];
            return 0;
        }
        for (int i = 0; i < 4; ++i)
        {
            int u = x + dx[i], v = y + dy[i], p = i / 2;
            if (!valid(u, v))
                continue;
            int w = d[x][y][k] + (k == p);
            if (w >= d[u][v][p])
                continue;
            d[u][v][p] = w;
            if (k == p)
                q.push_back({u, v, p});
            else
                q.push_front({u, v, p});
        }
    }
    cout << -1;
}
