#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m;
int dx[] = {0, 0, -1, 1}, dy[] = {-1, 1, 0, 0};
char a[N][N];
int d[N][N][2];
struct Node
{
    int x, y, p;
};
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    memset(d, -1, sizeof(d));
    queue<Node> q;
    q.push({1, 1, 0});
    d[1][1][0] = 0;
    while (!q.empty())
    {
        auto [x, y, p] = q.front();
        q.pop();
        if (x == n && y == m)
        {
            cout << d[x][y][p];
            return 0;
        }
        for (int i = 2 * p; i < 2 * p + 2; ++i)
        {
            int u = x + dx[i], v = y + dy[i];
            if (u < 1 || u > n || v < 1 || v > m || a[u][v] == '#')
                continue;
            int b = a[u][v] == '+' ? 1 - p : p;
            if (d[u][v][b] < 0)
            {
                d[u][v][b] = d[x][y][p] + 1;
                q.push({u, v, b});
            }
        }
    }
    cout << -1;
}
