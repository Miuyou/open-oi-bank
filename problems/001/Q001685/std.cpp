#include <bits/stdc++.h>
using namespace std;
const int N = 210;
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
string a[N];
struct node
{
    int x, y, s;
};
queue<node> q;
int d[N][N][32];
int main()
{
    int n, m;
    cin >> n >> m;
    memset(d, -1, sizeof(d));
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        for (int j = 0; j < m; ++j)
            if (a[i][j] == 'S')
            {
                d[i][j][0] = 0;
                q.push({i, j, 0});
            }
    }
    while (!q.empty())
    {
        auto [x, y, s] = q.front();
        q.pop();
        if (a[x][y] == 'T')
        {
            cout << d[x][y][s];
            return 0;
        }
        for (int i = 0; i < 4; ++i)
        {
            int u = x + dx[i], v = y + dy[i], t = s;
            if (u < 0 || u >= n || v < 0 || v >= m)
                continue;
            char c = a[u][v];
            if (c == '#')
                continue;
            if (c >= 'A' && c <= 'E' && !(s >> (c - 'A') & 1))
                continue;
            if (c >= 'a' && c <= 'e')
                t |= 1 << (c - 'a');
            if (d[u][v][t] != -1)
                continue;
            d[u][v][t] = d[x][y][s] + 1;
            q.push({u, v, t});
        }
    }
    cout << -1;
}
