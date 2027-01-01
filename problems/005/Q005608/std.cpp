#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m, dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
char a[N][N];

struct node
{
    int x, y, k;
};
deque<node> q;
int d[N][N][4];
bool vis[N][N][4];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    memset(d, 63, sizeof(d));
    for (int i = 0; i < 4; ++i)
    {
        d[1][1][i] = 0;
        q.push_back({1, 1, i});
    }
    while (!q.empty())
    {
        auto [x, y, k] = q.front();
        q.pop_front();
        if (vis[x][y][k])
            continue;
        vis[x][y][k] = 1;
        if (x == n && y == m)
        {
            cout << d[x][y][k];
            return 0;
        }
        for (int i = 0; i < 4; ++i)
        {
            int u = x + dx[i], v = y + dy[i], t = d[x][y][k] + (i != k);
            if (a[u][v] != '.' || d[u][v][i] <= t)
                continue;
            d[u][v][i] = t;
            if (i == k)
                q.push_front({u, v, i});
            else
                q.push_back({u, v, i});
        }
    }
    puts("-1");
}
