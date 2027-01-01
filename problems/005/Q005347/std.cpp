#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m, dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
char a[N][N];
struct node
{
    int x, y;
};
int d[N][N], f[N][N];
queue<node> q;
void bfs(int t[][N], bool water)
{
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        for (int i = 0; i < 4; ++i)
        {
            int u = x + dx[i], v = y + dy[i];
            if (a[u][v] != '.' || t[u][v] != -1)
                continue;
            if (!water && f[u][v] >= 0 && t[x][y] + 1 >= f[u][v])
                continue;
            t[u][v] = t[x][y] + 1;
            q.push({u, v});
        }
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    memset(f, -1, sizeof(f));
    memset(d, -1, sizeof(d));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == 'W')
            {
                f[i][j] = 0;
                q.push({i, j});
            }
    bfs(f, 1);
    d[1][1] = 0;
    q.push({1, 1});
    bfs(d, 0);
    cout << d[n][m];
}
