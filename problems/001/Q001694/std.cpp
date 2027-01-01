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
bool vis[N];
int d[N][5];
void flood(int x, int box)
{
    fill(vis, vis + n * m, false);
    queue<int> q;
    q.push(x);
    vis[x] = true;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int i = 0; i < 4; ++i)
        {
            int v = step(u, i);
            if (v == -1 || v == box || vis[v])
                continue;
            vis[v] = true;
            q.push(v);
        }
    }
}
int main()
{
    read();
    memset(d, -1, sizeof(d));
    queue<pair<int, int>> q;
    d[b][4] = 0;
    q.push({b, 4});
    while (!q.empty())
    {
        auto [x, k] = q.front();
        q.pop();
        if (x == t)
        {
            cout << d[x][k];
            return 0;
        }
        flood(k == 4 ? s : step(x, 3 - k), x);
        for (int i = 0; i < 4; ++i)
        {
            int u = step(x, 3 - i), v = step(x, i);
            if (u == -1 || !vis[u] || v == -1 || d[v][i] != -1)
                continue;
            d[v][i] = d[x][k] + 1;
            q.push({v, i});
        }
    }
    cout << -1;
}
