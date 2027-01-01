#include <bits/stdc++.h>
using namespace std;
const int N = 410;
int n, m, s, b, t;
string a[N];
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
void read()
{
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        for (int j = 0; j < m; ++j)
        {
            if (a[i][j] == 'S')
                s = i * m + j;
            if (a[i][j] == 'B')
                b = i * m + j;
            if (a[i][j] == 'T')
                t = i * m + j;
        }
    }
}
int step(int x, int i)
{
    int u = x / m + dx[i], v = x % m + dy[i];
    if (u < 0 || u >= n || v < 0 || v >= m || a[u][v] == '#')
        return -1;
    return u * m + v;
}
int d[N][N], cnt[N][N];
int main()
{
    read();
    queue<pair<int, int>> q;
    memset(d, -1, sizeof(d));
    d[s][b] = 0;
    q.push({s, b});
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        for (int i = 0; i < 4; ++i)
        {
            int u = step(x, i), v = y;
            if (u == -1)
                continue;
            if (u == y)
                v = step(y, i);
            if (v == -1)
                continue;
            int cost = cnt[x][y] + (u == y);
            if (d[u][v] < 0)
            {
                d[u][v] = d[x][y] + 1;
                cnt[u][v] = cost;
                q.push({u, v});
            }
            else if (d[u][v] == d[x][y] + 1)
                cnt[u][v] = min(cnt[u][v], cost);
        }
    }
    pair<int, int> ans = {INT_MAX, INT_MAX};
    for (int i = 0; i < n * m; ++i)
        if (d[i][t] >= 0)
            ans = min(ans, make_pair(d[i][t], cnt[i][t]));
    if (ans.first == INT_MAX)
        cout << -1;
    else
        cout << ans.first << " " << ans.second;
}
