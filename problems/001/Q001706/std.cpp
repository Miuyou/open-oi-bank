#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m, id[N][N], tot, num;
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
    cin >> n >> m >> num;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            if (!id[i][j] && a[i][j] == '#')
                flood(i, j);
}
int d[N][N], last[N * N], cnt[N * N];
int main()
{
    read();
    queue<pair<int, int>> q;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            if (!id[i][j])
                q.push({i, j});
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            if (id[i][j] && (i == 0 || i == n - 1 || j == 0 || j == m - 1))
            {
                d[i][j] = 1;
                q.push({i, j});
            }
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        int z = id[x][y];
        if (z)
            last[z] = max(last[z], d[x][y]);
        for (int i = 0; i < 4; ++i)
        {
            int u = x + dx[i], v = y + dy[i];
            if (!valid(u, v) || !id[u][v] || d[u][v])
                continue;
            d[u][v] = d[x][y] + 1;
            q.push({u, v});
        }
    }
    for (int i = 1; i <= tot; ++i)
        cnt[last[i]]++;
    for (int i = 1; i <= n * m; ++i)
        cnt[i] += cnt[i - 1];
    while (num--)
    {
        int t;
        scanf("%d", &t);
        printf("%d\n", cnt[min(n * m, t)]);
    }
}
