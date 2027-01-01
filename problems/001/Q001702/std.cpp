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
int seen[N * N], stamp;
int calc(int x, int y)
{
    int sum = 0;
    for (int k = 0; k < 4; ++k)
    {
        int u = x + dx[k], v = y + dy[k];
        if (!valid(u, v))
            continue;
        int p = id[u][v];
        if (p && seen[p] != stamp)
        {
            seen[p] = stamp;
            sum += sz[p];
        }
    }
    return sum;
}
int main()
{
    read();
    int best = 0, cnt = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
        {
            if (a[i][j] != '.')
                continue;
            for (int k : {0, 2})
            {
                int x = i + dx[k], y = j + dy[k];
                if (!valid(x, y) || a[x][y] != '.')
                    continue;
                stamp++;
                int s = 2 + calc(i, j);
                s += calc(x, y);
                if (s > best)
                    best = s, cnt = 1;
                else if (s == best)
                    cnt++;
            }
        }
    cout << best << " " << cnt;
}
