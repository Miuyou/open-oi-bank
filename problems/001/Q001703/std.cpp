#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m, id[N][N], sz[N * N], tot;
string a[N];
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
bool valid(int x, int y)
{
    return x >= 0 && x < n && y >= 0 && y < m;
}
void flood(int i, int j)
{
    queue<pair<int, int>> q;
    id[i][j] = ++tot;
    q.push({i, j});
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        sz[tot]++;
        for (int k = 0; k < 4; ++k)
        {
            int u = x + dx[k], v = y + dy[k];
            if (!valid(u, v) || id[u][v] || a[u][v] != '#')
                continue;
            id[u][v] = tot;
            q.push({u, v});
        }
    }
}
void read()
{
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            if (!id[i][j] && a[i][j] == '#')
                flood(i, j);
}
int d[N][N];
int main()
{
    read();
    queue<pair<int, int>> q;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            if (id[i][j])
                q.push({i, j});
    int ans = INT_MAX;
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        for (int k = 0; k < 4; ++k)
        {
            int u = x + dx[k], v = y + dy[k];
            if (!valid(u, v) || a[u][v] == 'X')
                continue;
            if (!id[u][v])
            {
                id[u][v] = id[x][y];
                d[u][v] = d[x][y] + 1;
                q.push({u, v});
            }
            else if (id[u][v] != id[x][y])
                ans = min(ans, d[u][v] + d[x][y]);
        }
    }
    cout << (ans == INT_MAX ? -1 : ans);
}
